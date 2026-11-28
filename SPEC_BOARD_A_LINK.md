# Specifica: collegamento K50 - K22 e bootloader (Board A)

Stato: bozza del 2026-11-25. Scritta senza compilatore né hardware. Quello che viene dalla memoria o da un'ipotesi è marcato "da verificare".

## 1. Ruoli e collegamenti

| Chip | Ruolo | Note |
|---|---|---|
| K22 (IC1, PIC18F26K22, DIL28) | Esegue il firmware utente, 64 MHz (cristallo 16 MHz, PLL x4) | Ha il bootloader nostro |
| K50 (U$5, PIC18F14K50, SOIC20, 5V) | Ponte USB-seriale, reset e download del K22 | Cristallo 12 MHz |

| Rete | Collegamento | Uso |
|---|---|---|
| `PORTC6` | K22 RC6 (TX) -> K50 RB5 (RX) | Seriale K22 verso K50 |
| `PORTC7` | K50 RB7 (TX) -> K22 RC7 (RX) | Seriale K50 verso K22 |
| `PORTB4` | K50 RB4 -> R33 (1 kOhm) -> K22 RB4 | Linea di download, attiva bassa |
| `K50_RESET` / `REMOTE_RESET` | K50 RC4 -> R31 (1 kOhm) -> U3 -> reset di MCLR | Reset del K22, attivo alto; R32 (10 kOhm) a massa |

Le funzioni TX e RX dei pin RB5 e RB7 del K50 sono a memoria: da verificare nel datasheet del 14K50 (remapping dell'EUSART).
Velocità proposta: 115200 bit/s. L'errore di baud va calcolato per entrambi i chip (K50 a 12 MHz, K22 a 64 MHz). Da verificare.

## 2. Due modi di funzionamento

Il modo lo decide `PORTB4`, controllata dal K50.

| Modo | `PORTB4` | Cosa succede |
|---|---|---|
| Download | bassa | Il K50 è un ponte **trasparente** tra USB e seriale. Il PC parla direttamente con il bootloader del K22. GCP non c'entra. |
| Applicazione | alta (K50 in ingresso) | Sulla seriale passa solo GCP. |

Sequenza di ingresso nel download:
1. Il K50 porta `PORTB4` bassa.
2. Il K50 dà un impulso su RC4 (reset del K22).
3. Il K22 riparte, il bootloader legge RB4 e resta in attesa dei messaggi.
4. A fine trasferimento il PC manda `RUN`. Il K50 rilascia `PORTB4` (la mette in ingresso) e dà un altro reset.

Il K50 non deve mai portare `PORTB4` alta: solo bassa o in ingresso. Il livello alto lo dà il pull-up interno del K22, alla sua tensione.

## 3. Collegamento applicativo (GCP)

Verificato su `pgim_gcp.c` (righe 1958-2034):
- Comando di un byte: `>` poi `A` (risposta `a`), poi il byte di comando, che l'altro lato ripete come conferma. Chi invia chiude con `PG_OK`.
- Lato trasmettente (`pg_gcp_command`) serve una sessione aperta (`engage`, che invia anche la versione).
- Il lato ricevente (`pg_gcp_rx_command`) tiene il comando in una variabile locale `ctemp` e **non lo consegna al programma**. Il commento nel codice lascia il punto aperto.

Da fare in GCP prima di usarlo: rendere disponibile il comando ricevuto (variabile globale o funzione di richiamo).

Comandi proposti, K22 verso K50 (bozza):

| Byte | Comando | Risposta |
|---|---|---|
| `0x01` | SLEEP | ok, oppure "occupato" se l'USB è configurato |
| `0x02` | PING | ok |
| `0x03` | USB_STATE | 1 byte in modalità dati |

Sleep e risveglio:
- Il K50 rifiuta lo sleep se l'USB è collegato e configurato.
- Il risveglio è un byte qualsiasi sulla seriale (interrupt-on-change su RB5, da verificare nel datasheet). Il primo byte si perde: il K22 manda un byte vuoto `0x00` (GCP lo ignora fuori sessione), aspetta circa 5 ms, poi avvia GCP.
- Sleep e risveglio non toccano `PORTB4`.

## 4. Bootloader (nostro)

Scelte di base:
- Scritto in XC8, **non** basato su GCP completo. Si riusa il CRC-32 IEEE 802.3 del contratto (sez. 2.4), calcolato byte per byte senza tabella per risparmiare ROM.
- Messaggi indipendenti dal trasporto: se in futuro si passa a GCP, i contenuti restano gli stessi.

Mappa della flash (da verificare sul datasheet del 26K22):
- Bootloader all'inizio, nell'area di avvio, protetta in scrittura (bit di protezione del blocco di avvio).
- Applicazione dopo il bootloader, con scostamento di codice (opzione `codeoffset` di XC8, nome da verificare) e vettori di interrupt rimandati all'applicazione.
- Dimensione del blocco di scrittura e di cancellazione: 64 byte (da verificare).

Frame (bozza):

```
PC -> bootloader :  0xA5 | CMD | LEN | PAYLOAD (LEN byte) | CRC32 (4 byte, little-endian, su CMD+LEN+PAYLOAD)
bootloader -> PC :  0x5A | STATO | LEN | PAYLOAD | CRC32
```

| CMD | Nome | Payload | Risposta |
|---|---|---|---|
| `0x01` | INFO | - | versione, dimensione blocco, indirizzo inizio applicazione |
| `0x02` | ERASE | indirizzo (3 byte), numero blocchi (1 byte) | stato |
| `0x03` | WRITE | indirizzo (3 byte), dati (fino a 64 byte) | stato |
| `0x04` | CRC | indirizzo (3 byte), lunghezza (2 byte) | CRC-32 della zona |
| `0x05` | RUN | - | stato, poi salta all'applicazione |

| STATO | Significato |
|---|---|
| `0x00` | ok |
| `0x01` | CRC del frame errato |
| `0x02` | comando sconosciuto |
| `0x03` | indirizzo non valido (anche zona del bootloader) |
| `0x04` | scrittura fallita |

Regole di sicurezza:
- Il bootloader rifiuta ogni cancellazione o scrittura nella propria zona.
- Dopo ogni `WRITE` rilegge il blocco e lo confronta.
- A fine trasferimento il PC chiede `CRC` sull'intera immagine e lo confronta con il CRC-32 del file.
- RB4 viene configurato come ingresso digitale con pull-up e letto dopo una breve attesa, perché dopo il reset può essere analogico.
- Se `PORTB4` è alta (nessun download) si avvia subito l'applicazione, se la zona applicazione non è vuota.
- Se `PORTB4` è bassa ma non arriva nessun frame valido entro un tempo limite (da fissare, per esempio 10 s), si avvia l'applicazione.

Lato PC (Gim): servono la classe del protocollo e il caricatore, con `crc32_gcp` già presente in `gim_picgim.cc`. Il formato del file è l'HEX di XC8.

## 5. Firmware del K50: nucleo e applicazione

Decisione del 2026-11-25: il K50 ha un **nucleo** nella zona di reset e, sopra, un'**applicazione**. Il nucleo contiene i servizi pesanti (pila USB CDC, scrittura della flash, CRC-32) e l'applicazione li usa tramite una tabella di salti. Così c'è una sola pila USB. Il ripiego per recuperare il K50 resta l'ICD, che in sviluppo si userà spesso.

Memoria del PIC18F14K50 (verificata sul datasheet, mappa della memoria programma, figura 3-1):
- Memoria programma da `0000h` a `3FFFh`, cioè 16 KB (il 13K50 arriva a `1FFFh`).
- Vettore di reset `0000h`, interrupt ad alta priorità `0008h`, interrupt a bassa priorità `0018h`.
- Contatore di programma a 21 bit, stack hardware a 31 livelli.

Mappa proposta (le dimensioni vanno misurate con il compilatore):

| Indirizzo | Contenuto |
|---|---|
| `0000h` | Vettore di reset, nel nucleo |
| `0008h`, `0018h` | Vettori di interrupt, nel nucleo: smistano USB e applicazione |
| `0020h` (da fissare) | Tabella dei servizi, una `GOTO` per voce |
| dopo la tabella | Nucleo: pila USB CDC, scrittura flash, CRC-32 |
| inizio applicazione (da fissare) | Applicazione: ponte USB-seriale, reset, sleep, comandi |
| `3FFFh` | Fine della flash |

L'inizio dell'applicazione deve cadere su un confine di blocco di cancellazione (dimensione da verificare).

Servizi proposti (bozza, indice nella tabella):

| N. | Servizio |
|---|---|
| 0 | Versione della tabella |
| 1 | `usb_init` |
| 2 | `usb_servizio` |
| 3 | `cdc_scrivi` |
| 4 | `cdc_leggi` |
| 5 | `flash_cancella` |
| 6 | `flash_scrivi` |
| 7 | `crc32` |
| 8 | `entra_in_bootloader` |

Regole:
- La tabella sta a un indirizzo fisso e resta valida anche se il nucleo viene ricompilato. L'applicazione controlla il numero di versione prima di usarla.
- La RAM usata dal nucleo è riservata nel progetto dell'applicazione, ricavandola dal file di mappa del nucleo (le variabili locali sovrapposte di XC8 non devono collidere).
- I vettori di interrupt restano nel nucleo: l'USB è servito dal nucleo, il resto è inoltrato ai vettori dell'applicazione (indirizzo di inizio più `08h` e più `18h`).
- Il nucleo rifiuta la scrittura o la cancellazione sotto l'inizio dell'applicazione.
- Il nucleo si aggiorna solo con l'ICD. L'applicazione si aggiorna da USB (porta CDC), con lo stesso frame del K22 (sezione 4), quindi Gim ha un solo protocollo per i due chip.
- Ingresso nel bootloader: un pin letto al reset (liberi sul K50: RB6, RC3, RC5, RC6, RC7) oppure il servizio `entra_in_bootloader` chiamato dall'applicazione.
- Lo stack hardware ha 31 livelli: le chiamate annidate fra applicazione e nucleo vanno contate.
## 6. Punti aperti

- GCP: consegna del comando ricevuto al programma (sez. 3).
- GCP v0.1 non è provato su PIC, e ha bug noti (contratto sez. 3).
- File MCU di PicGIM per K22 e K50: non esistono (ci sono solo 14K22 e 87K22).
- Il K50 deve fare il ponte USB-seriale: PicGIM non ha un modulo USB.
- Dimensione del codice del bootloader in XC8: da misurare.
- Velocità e errore di baud, pin EUSART del K50, interrupt-on-change su RB5.
- Cosa succede se una shield tiene bassa `PORTB4` all'accensione (entrerebbe in download).
- Tempo limite del download e controllo di validità dell'applicazione.
- Dimensione del nucleo in XC8, RAM libera per l'applicazione, opzioni XC8 per indirizzi fissi e RAM riservata.
- Licenza dello stack USB di Microchip (MLA) rispetto alla GPL di PicGIM; VID e PID da usare.
- Scelta del pin di ingresso nel bootloader del K50.
