# Specifica: pgim_audio (uscita audio da flash, PIC18F4620)

Stato: bozza. Scritta sul PC di lavoro senza compilazione né prove. Da verificare su hardware.

## 1. Scopo

Riprodurre clip audio di parole precalcolate, memorizzate in una flash SPI esterna, su un'uscita PWM filtrata.
Il PIC non fa sintesi, non converte testo e non conosce fonemi o lingua. Riceve un indirizzo e una lunghezza, legge la flash e suona.

Fuori scopo: sintesi formantica sul PIC, conversione grafemi-fonemi, decodifica di formati diversi da quelli elencati in 4.

## 2. Hardware

| Voce | Valore | Nota |
|---|---|---|
| MCU | PIC18F26K22 (target, DIL28, schema WePIC/BoardA) | Cristallo Q1 16 MHz, PLL x4 = 64 MHz, Tosc = 15,625 ns, Fosc/4 = 16 MHz (da confermare nei fuse) |
| Uscita | CCP1, modo PWM singola uscita, pin RC2 | `PG_PWM_1_ENHANCED` = DISABLE |
| Memoria | MX25L6406 (64 Mbit = 8 MB), SPI | `pgim_external_memory.c` |
| Filtro | RC passa-basso del 1° ordine, R = 10 kΩ, C = 3,9 nF | fc ≈ 4,1 kHz |
| Amplificatore | da scegliere, pilota l'altoparlante | fuori dal modulo |

Il filtro del 1° ordine lascia un fruscio residuo alla portante. Per il parlato "chiaro ma non perfetto" è accettabile. Un 2° ordine è un'opzione per dopo.

## 3. PWM: registri e scelta del periodo

Parametri scelti:
- `PR2 = 63`, prescaler Timer2 = 1 (`T2CKPS1:0 = 00`).
- Periodo PWM = (PR2 + 1) × 4 × Tosc = 64 × 4 × 15,625 ns = 4 µs, cioè **250 kHz**.
- Il valore di duty in cicli di Tosc va da 0 a 256. Un campione a 8 bit (0..255) è **direttamente** il valore del duty.

Scrittura di un campione `s` (0..255):
```
CCPR1L        = s >> 2;        // 8 bit alti
CCP1CONbits.DC1B1 = ( s >> 1 ) & 1;
CCP1CONbits.DC1B0 = s & 1;
```

Niente float, niente moltiplicazioni, niente chiamate a `pg_pwm_dutycycle()`. La funzione esistente `pgim_pwm` usa `_pg_float` e non va nel percorso del campione (vedi `TODO_PICGIM.md`).

Inizializzazione: `pg_pwm_set()` non serve, perché fissa un periodo diverso. Si scrivono `PR2`, `T2CON` e `CCP1CON<1:0>` (modo PWM) direttamente, oppure si usa `pg_pwm_set()` con periodo 4 µs e si verifica che produca PR2 = 63.

## 4. Campionamento a 8 kHz

- Timer1 a 16 bit, prescaler 1, clock Fosc/4 = 16 MHz.
- Periodo di campionamento: 16 MHz / 8000 Hz = **2000 cicli**.
- Precaricamento di Timer1: 65536 − 2000 = 63536 = **0xF830**.
- Interruzione Timer1 a ogni campione.

Budget: a 16 MIPS, 2000 cicli per campione. Il percorso dell'interruzione (leggere il campione, scrivere i registri, avanzare il puntatore) deve restare sotto le 50 istruzioni.

## 5. Formato dei dati

Il formato v1 è **ADPCM IMA a 4 bit, 8 kHz**: circa 4 KB al secondo.

Motivo, dai conti della sessione: con PCM a 8 bit, mille parole di 0,5 s per lingua sono circa 4 MB per lingua, quindi 8 MB per due lingue, senza spazio per l'indice. L'ADPCM porta a circa 2 MB per lingua.

Il PCM 8 bit grezzo resta solo per il test di hardware (un tono o una parola nota).

Decodifica ADPCM: in una routine fuori dall'interruzione, a blocchi, in un buffer di campioni a 8 bit. L'interruzione legge solo da quel buffer. Tabelle di step e indice in ROM (`static const`).

## 6. Buffer e flusso dalla flash

- Buffer circolare da **512 byte** in RAM, diviso in due metà da 256 byte. 256 byte è la dimensione di pagina della flash (`PGIM_EXTERNAL_MEMORY_PAGE_SIZE`).
- Quando una metà viene consumata, la rete di servizio (main loop) la riempie leggendo 256 byte dalla flash.
- A 8 kHz, una metà dura 256 campioni = 32 ms. Il tempo di lettura SPI di 256 byte a una frequenza prudente (per esempio il clock più basso usato in `pgim_external_memory.c`, FOSC/64 = 625 kHz) è circa 3–4 ms. Il margine c'è.
- Il riempimento **non** avviene nell'interruzione: l'SPI bloccante dentro l'ISR romperebbe il tempo di campionamento.
- Underrun (metà non pronta): l'uscita va a **128** (silenzio, punto medio) e si imposta un flag di errore.

## 7. API proposta

```
_pg_int8 pgim_audio_init   ( void );                            // PWM, Timer1, buffer; non avvia nulla
_pg_int8 pgim_audio_play   ( _pg_Uint32 address, _pg_Uint32 length_bytes );  // avvia un clip
_pg_int8 pgim_audio_stop   ( void );                            // ferma e porta l'uscita a 128
_pg_Uint8 pgim_audio_busy  ( void );                            // 1 se un clip è in corso
_pg_int8 pgim_audio_service( void );                            // da chiamare nel main loop: riempie i buffer
```

Codici di ritorno: `PG_OK` o `PG_NOK`, con errore registrato tramite `pg_error_set()` come negli altri moduli.

Fine clip: quando `length_bytes` finisce, `busy` torna 0 e l'uscita resta a 128. Il passaggio al clip successivo lo gestisce il chiamante.

## 8. Configurazione del progetto

Regola (decisa 2026-11-24): il firmwareista abilita solo i moduli che usa. `pgim_module_setup.h`, dopo l'inclusione dei setup pubblici, forza le dipendenze con `#undef` / `#define` e segnala la forzatura con `#warning`. Se il firmwareista ha impostato `PG_DISABLE` su una dipendenza, la regola la riabilita e avvisa. Il controllo con `#error` resta solo per i conflitti hardware (per esempio SPI e I2C insieme).

- `PGIM_SPEECH` richiede `PGIM_AUDIO`, `PGIM_VOCAB`, `PGIM_SPI`, `PGIM_TIMER`, `PGIM_PWM`, `PGIM_EXTERNAL_MEMORY`, `PGIM_CAL_DELAY`.
- `PGIM_AUDIO` richiede `PGIM_PWM`, `PGIM_TIMER`, `PGIM_EXTERNAL_MEMORY`, `PGIM_SPI`, `PGIM_CAL_DELAY`.
- `PGIM_AUDIO_ADPCM` (decoder) è richiesto da `PGIM_SPEECH` e da chi usa clip ADPCM.

Valori da impostare in `pgim_module_setup_public.h` e `pgim_pwm_setup_public.h`:
- `PGIM_PWM = PG_ENABLE`, `PGIM_PWM_1 = PG_ENABLE`, `PGIM_PWM_2 = PG_DISABLE`
- `PG_PWM_1_ENHANCED = PG_DISABLE`
- `PGIM_SPI = PG_ENABLE`
- `PGIM_EXTERNAL_MEMORY = PG_ENABLE`
- `pgim_audio` nuovo modulo con `PGIM_AUDIO = PG_ENABLE`

Il modulo `pgim_audio` non deve usare `pgim_pwm` per il percorso del campione. Può usarlo solo per l'inizializzazione.

## 9. Criteri di accettazione (su hardware)

1. Tono di prova a 1 kHz (PCM 8 bit in flash): forma d'onda pulita all'oscilloscopio dopo il filtro, senza errori a runtime.
2. Clip di una parola: riproduzione con durata corretta (± 1 campione ogni 8000).
3. Sequenza di 20 parole in ADPCM dal vocabolario: intelligibile a un ascoltatore di prova.
4. Nessun underrun in una riproduzione di 10 secondi.

## 10. Aperti

- Il clock SPI del programmatore e quello del PIC target: quale frequenza per la lettura della flash? (verificare il datasheet MX25L6406.)
- L'ADPCM è quello IMA standard o una variante? Serve un test di compatibilità con il codificatore sul PC.
- Pausa tra clip: silenzio fisso o transizione?
- Il PWM occupa RC2: il pin è libero nel progetto dell'utente?
- Il fruscio del filtro del 1° ordine è accettabile, o serve il 2° ordine?

## 11. Dipendenze e verifiche

- Bug in `pgim_pwm.c` (assegnazione `_100` prima della `case`): non tocca `pgim_audio`, ma va corretto se si usa `pg_pwm_set()`.
- `SetDCPWM1()` e `OpenPWM1()` sono macro di plib: verificare la definizione nel progetto prima di usarle.
- Test: nessun simulatore è ancora previsto per la flash SPI. La prova principale è su hardware.
