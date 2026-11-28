# TODO PicGIM (ora nel repo PGX, "casa nostra")

Aggiornato: 2026-11-28. Lista aperta. Questo file e' stato copiato da PicGim (`I:\GitHub Asy\PicGim\TODO_PICGIM.md`): da qui in poi si aggiorna solo questa copia.

## Spostamento su PGX (decisione 2026-11-28)
Il porting XC8 va nel repo `gKript/PGX`, branch `xc8-port`, come unico commit. Il repo PGX contiene gia' 22 commit del 2020-2021 (PicGIM-X), senza antenato comune con PicGIM: nessun push forzato, nessuna storia persa. Le sorgenti usano i prefissi `pgx_`/`PGX_`/`PGIMX_` (script `tools/rename_pgim_to_pgx.py`).

- [x] Clone di PGX in `I:\GitHub Asy\PGX`, branch `xc8-port` da `master` (b540367). Nessun push.
- [x] Sorgenti PicGIM rinominate in PGX e messe nell'albero di lavoro (149 file + test), line ending come in HEAD.
- [x] Confronto con le versioni del 2021 dei 32 file in comune: portato il firmware del downloader (`pgx_flash_lvp_erase_program_memory_block`, `pgx_flash_lvp_write_fuses`, `pgx_serial_read_byte/write_byte`, `pgx_initialize`, costanti `PGX_CONST_*`, `PGX_PARALLEL_MODE`/`PGX_SERIAL_MODE`, pin A0 corretti).
- [x] `pgx_delay.c/.h` del 2021 tolti (doppione, tipi in conflitto); i ritardi usano `_delay()` con costanti da `PGX_CLOCK_HZ`, `_XTAL_FREQ` in Hz.
- [x] Interruttori LCD `PGX_LCD_HD44780_PUT_CHAR` e `PGX_LCD_HD44780_PRINT_DELAY` (default: nessun ritardo extra).
- [x] Progetto MPLAB X `PicGIMX.X`: sorgenti, include, macro e sorgente del downloader aggiornati; costruisce con XC8 (13104 byte, 20%).
- [x] Documentazione e coordinamento copiati in PGX: `CLAUDE.md`, `SYNC/` (contratto e log), `PicGIM_Documentation/`, `SPEC_*.md`, `PROXIMA_CHECKLIST.md`, `TODO_PICGIM.md`.
- [x] Censimento moduli e script (`tests/census/`): 20 moduli su 27 compilano con il loro corpo; con SERIAL+SSP+GCP anche la combinazione. Test USART in gpsim 14/14, test ritardi (+0,1% msec e sec, +10% usec a 40 MHz).
- [x] `PicGIM_Documentation - Copia` (duplicato): non portato, deciso 2026-11-28. Resta in PicGim.
- [x] Portati `PicGIM_Examples` e `PicGIM_installer` (2026-11-28).
- [ ] Non ancora portati: `PicGIM_MPlab_8`, `PicGIM_MPlab_X` (il progetto MPLAB originale; ora c'e' `PicGIMX.X`). Decidere.
- [ ] (Da mettere a posto, 2026-11-28: probabilmente gia' in Gim, da verificare.) `CLAUDE.md` chiede in PicGim `SYNC\HANDOFF.md`, `scripts\inizio_sessione.ps1` e un hook `SessionStart` in `.claude\settings.json`. Nessuno dei tre esiste ancora, ne' in PicGim ne' in PGX.
- [ ] Documenti da riscrivere con i nomi nuovi: `SYNC/COMM_CONTRACT.md`, `SPEC_PGIM_CONFIG.md`, `SPEC_PGIM_AUDIO.md`, `SPEC_BOARD_A_LINK.md`, la documentazione (Doxygen): oggi citano `PicGIM`, `pgim_`, `PG_`.
- [ ] Accordi con Gim (punto 6): `gimaitrain` emette `pg_ai_*` -> `pgx_ai_*`; `COMM_CONTRACT.md` sezioni 4.4/4.5; Builder (ticket #33) legge `PGIMX_*`. Il repo Gim non si tocca senza un ok esplicito.
- [ ] Memoria di progetto e issue #31 su gKript/PicGIM: commento con il rimando a PGX, poi decidere se chiudere.
- [ ] Commit unico su `xc8-port` (circa 160 file), rivisto insieme. Push e PR: decisione a parte.
- [ ] Prova GCP con il remoto simulato (co-simulazione su PC), dopo il rename definitivo.
- [ ] Prima del push: il repo PicGim ha ~90 file modificati non committati e Gim ha `cc3bf13` in locale. Non toccati; da decidere a parte.

## Cosa manca nel codice (dopo lo spostamento)
- [ ] SPI (`spi.h`), I2C (`i2c.h`), PWM (`SetDCPWM1/2`): librerie C18. Da queste dipendono LCD_PCD8544, EXTERNAL_MEMORY, AMG88XX.
- [ ] FLASH (`pgx_flash.c`): `_asm ... _endasm` da tradurre (5 punti).
- [ ] `main.c` del firmware principale (3 `_asm`); la cartella `sandbox/` non e' stata toccata.
- [ ] `write_fuses` e la routine di cancellazione: portate dal 2021, non verificate sul datasheet ne' sull'hardware (il percorso della seconda fase di `write_fuses` va controllato).
- [ ] Ritardi: misurati solo a 40 MHz; a 20/8/4 MHz compilano ma non sono misurati.
- [ ] `put_p_char` del 2021 aspetta 1 ms dopo ogni carattere: nel porting questo ritardo e' solo come opzione in `put_char`.
- [ ] Il modello AI compila, ma non ha un test di esecuzione.
- [ ] Gli avvisi di `pgx_error.c` (indirizzo di variabile locale) e il ramo C18: C18 non c'e' su questo PC, il ramo C18 non e' piu' provato.



## Porting di tutta PicGIM a XC8 (issue #31, deciso dall'utente il 2026-11-26)
**Decisione 2026-11-27: solo XC8.** Il codice non ha piu' rami C18 (`__18CXX` tolto da tutti i file; `pgim_compiler.h` controlla che il compilatore sia XC8). Il ramo C18 resta nella storia git. Le liste sotto sono da leggere con questa decisione.
Strategia: rami `#if defined( __XC8 )` che lasciano identico il ramo C18; numeri interi al preprocessore (`SPEC_PGIM_CONFIG.md` 3.7). Verifica: ogni `src/*.c` compilato da solo con XC8 4.00 per il 18F4620, prima con la configurazione di serie, poi con un modulo abilitato alla volta (`-DPGIM_<MODULO>=PG_ENABLE`, possibile grazie alle guardie `#ifndef`). Script di censimento: per ora nella cartella di lavoro di Claude su Proxima, da portare in `tests/`.
- [x] Strato 1: `include/pgim_compiler.h` (C18 o XC8, `__18CXX` sotto XC8, `<xc.h>`, `Delay*TCYx` sopra `_delay()`), tipi a 24 bit (`__int24`), niente `delays.h` sotto XC8.
- [x] Strato 2, configurazione: `pgim_config.h` di serie; `PG_CLOCK_HZ` e `PG_USER_SUPPLY_MV` interi (con `PG_CLOCK` [MHz] e `PG_USER_SUPPLY_VOLT` [V] calcolati per il codice); nei file dei chip `PG_MAX_OSC_FREQ_HZ`, `PG_MCU_SUPPLY_MV_MAX/MIN`; `PGIM_SENSOR_ADC_REF_MV`; controlli `#if` riscritti con interi; guardie `#ifndef` in `pgim_project_setup_public.h` e nei 29 interruttori di `pgim_module_setup_public.h`.
- [x] Risultato con la configurazione di serie: 33 file su 33 compilano con XC8 (ma quasi tutti i moduli sono disabilitati, quindi poco codice e' compilato davvero).
- [x] Bug corretto (trovato da XC8): `pgim_flash_lvp.c` riga 358, `for( n = 0 ; n < 6 ; n + 2 )` non terminava mai; ora `n += 2`.
- [ ] Bug delle unita' corretto dalla conversione, da verificare su hardware: con l'oscillatore interno tutti i file dei chip ridefinivano `PG_CLOCK` in Hz mentre il codice lo usa in MHz.
- [ ] Da chiarire: `pgim_18f4620.h`, oscillatore interno: valore 8 MHz ma il commento dice PLL x4 = 32 MHz. `pgim_18f97j60.h`: era `PG_CLOCK 31`, interpretato come 31 kHz (INTRC).
- [x] Strato 3: `rom` -> `const`, `far` -> niente, `near` -> `__near` sotto XC8 (`pgim_compiler.h`); tutti gli include diretti di `delays.h` (picgim.h, buzzer, encoder, lcd_hd44780, e due file di pgim_box) passano da `pgim_compiler.h` sotto XC8.
- [x] Censimento per modulo (2026-11-26, XC8 4.00, 18F4620, tutti i `src/*.c`): compilano 17 moduli su 29: ERROR, CAL_DELAY, FTOA, PRS, ENDIAN, 3WIRE, FLASH_LVP, EE, EVENTS, AD_CONVERTER, TIMER, FONT, LCD_HD44780, BUZZER, ENCODER, SENSOR (con AD_CONVERTER), RTC_DS1302 (con 3WIRE).
- [x] USART: `include/pgim_usart.h` scritto sui registri XC8 (OpenUSART, CloseUSART, DataRdyUSART, ReadUSART, WriteUSART, BusyUSART), al posto di `usart.h`. Costanti USART_* ora bit da combinare con `|`. Il modulo SERIAL compila da solo. Corretto anche un `return` mancante in `pg_serial_baudrate_converter` (valore indefinito fuori range). Da provare in gpsim e poi su hardware.
- [ ] Librerie periferiche di C18 da sostituire: SPI (`spi.h`), I2C (`i2c.h`), PWM (`SetDCPWM2` e simili). `dac8211.c` (box) usa ancora `usart.h`, `putsUSART`, `getsUSART`: da fare se il box serve. Da questi dipendono anche LCD_PCD8544 e EXTERNAL_MEMORY (SPI) e AMG88XX (I2C).
- [ ] FLASH: blocchi `_asm ... _endasm` da tradurre per XC8.
- [x] SSP e GCP (2026-11-27): tolte tutte le 67 chiamate attive al display LCD (debug del CRC e della sessione). Struct GCP definite una sola volta, nell'header, col layout usato dal `.c` (nell'header il campo `xbuffer_length` era prima dell'`xbuffer_mode`: due layout per lo stesso tipo). `strcpypgm2ram` / `strcmppgm2ram` sostituite da copia e confronto di esattamente 4 byte (il vecchio clone scriveva anche il terminatore, un byte oltre il campo). Corretti tre `return` mancanti: `pg_gcp_rx_data_read`, `pg_gcp_send_byte_serial`, `pg_gcp_reset`. Catena SERIAL + SSP + GCP: compila, 33/33 file.
- [x] Test del driver USART in gpsim (`tests/usart`, loopback RC6-RC7): 14/14 caratteri tornano indietro, 0 errori, 0 timeout. Controllo negativo senza loopback: timeout alla prima lettura. Prova del driver, non del protocollo GCP.
- [ ] Prova GCP in gpsim: gpsim 0.32 non supporta due processori nella stessa sessione (`processor p18f4620 remote` e' un errore di sintassi). Il remoto va simulato con uno stimolo (`asynchronous_stimulus` con i byte di risposta a cicli fissi, generato da uno script) oppure con un secondo processo gpsim collegato per socket, da verificare.
- [ ] Da fare, sempre per GCP/SSP: i tre avvisi `/*` dentro commento a blocco (cosmetici). Da provare in gpsim: il protocollo.
- [ ] Errori di codice che C18 tollerava (vecchio elenco, GCP/SSP risolti sopra): GCP, `struct pg_gcp_str_version` definita due volte (header e .c); SSP, stampa di debug `pg_lcd_hd44780_put_char( 0 , tx_crc )` nel calcolo del CRC, che richiede il modulo LCD; GKH32 usa `GKPRS_MASK_*` di PRS senza dichiarare la dipendenza; DDS_AD9851 incompleto (il suo `_setup_public.h` e' commentato in `pgim_module_setup.h`).
- [ ] Bug segnalato da XC8 con PGIM_ERROR: `pgim_error.c` restituisce l'indirizzo di una variabile locale (`res`, -Wreturn-stack-address).
- [ ] Poi: i `#pragma` (825 righe: config, udata, code, interrupt), il bootloader `main.c`, il link di un programma completo e la prova in gpsim.
- [ ] Rischio da verificare: C18 non promuove i `char` a `int` nelle espressioni (per default), XC8 si'. Calcoli a 8 bit che contano sul traboccamento possono cambiare risultato.
- [ ] Il ramo C18 non e' piu' compilabile qui (C18 non e' installato su Proxima): le modifiche lo lasciano identico per costruzione, ma va provato dove c'e' C18.

## Board A: programmatore su PIC fisso + socket
Il PIC fisso fa da programmatore ICSP/LVP verso il PIC sullo zoccolo, che esegue l'HEX.
Schema WePIC/BoardA (GK_A_1.0.sch, più recente): U$5 = PIC18LF14K50 in SOIC20, programmatore fisso (USB). IC1 = PIC18F26K22 in DIL28, target sullo zoccolo.
Nessun bootloader sul target.
Nota 2026-11-25: questa sezione descrive l'idea iniziale (programmatore ICSP/LVP, nessun bootloader). La decisione attuale e' un bootloader su entrambi i chip: vedi "Decisioni hardware Board A". Le voci sul modulo flash LVP restano solo come riserva.

- [ ] Abilitare `PGIM_FLASH_LVP` nel firmware del programmatore (il modulo serve solo al PIC fisso).
- [ ] Correggere `pg_flash_lvp_send_command`, riga ~152: `( (HB << 8) & HB )` azzera sempre il payload di TBLWR. Va `|`. Da verificare dopo la correzione.
- [ ] Verificare i tempi di `pgim_flash_lvp` per ogni MCU del socket: il file e' scritto per DS39643B / 18F8722 e dice che non tutti i parametri sono definiti in configurazione.
- [ ] Tabella dei dispositivi: memoria, blocchi, indirizzi dei config bits, ID, tempi. Serve la lista dei modelli sul socket.
- [ ] Lettura e confronto dell'ID del dispositivo prima della scrittura; rifiutare la scrittura se non corrisponde all'HEX.
- [ ] Parser HEX in streaming (riga per riga), senza tenere l'immagine intera in RAM.
- [ ] Verifica dopo la scrittura con CRC-32 (IEEE 802.3, come nel contratto 2.4).
- [ ] Config bits: scrivere solo valori da una lista ammessa, per non rendere il target non programmabile.
- [ ] Gestione dell'alimentazione del socket: sequenza di accensione e spegnimento dal programmatore.
- [ ] Ricezione dell'HEX dal PC o dal Raspberry (protocollo da definire: SSP/GCP o altro).

Nota: il firmware dell'utente sul target gestisce da solo i propri enable/disable dei moduli PicGIM.
Il programmatore non deve conoscerli.

## Modello AI
- [ ] Confermare la sostituzione di `include/pgim_ai_model.h` (prototipo) con il modello generato da Gim.
- [ ] Ripetere il test gpsim 16/16 su quel header prima di chiudere la sostituzione.

## Bug e verifiche del codice
- [ ] `pg_gcp_tx_string`: l'indice non avanza sui caratteri normali (contratto sez. 3).
- [ ] SSP `pg_ssp_tx`/`pg_ssp_rx`: indice a 8 bit su lunghezze a 16 bit (contratto sez. 3).
- [ ] SSP `pg_ssp_tx`: debug `pg_lcd_hd44780_put_char` lasciato nel codice con CRC attivo (contratto sez. 3).
- [ ] `pg_gcp_flag_set/get`: tipo `_pg_Uin8` (refuso).
- [ ] `pgim_pwm.c` righe 351 e 371: l'assegnazione di `pg_pwm_1/2_dutycycle_100` sta prima della `case`, quindi non viene mai eseguita. Effetto: `pg_pwm_set()` ricalcola con un valore sbagliato.
- [ ] `pgim_pwm.c` `pg_pwm_dutycycle()`: calcolo in `_pg_float` a ogni chiamata (lento, non adatto all'audio).
- [ ] `pgim_pwm.c` `pg_pwm_shutdown()` e `pg_pwm_restart()`: `if ( ECCP1ASbits.ECCPASE = 0 )` usa `=` invece di `==`.
- [ ] Compilazione con XC8 V4.00 per tutti i moduli modificati (CRC-32 GCP, `pgim_ai_input`, `pgim_ai_net`).

## Contratto
- [ ] Sez. 2.2: completare i comandi S, M, Q, G, R, A ancora "da verificare".
- [ ] Sez. 4: sostituire il riferimento a C18 con XC8 dove serve.

## Decisioni di architettura (2026-11-24)
- [x] Moduli e componenti: un **modulo** è ciò che il firmwareista abilita in `pgim_module_setup_public.h`. Un **componente interno** serve a un modulo, non viene abilitato a mano (in C: funzioni `static` e header non pubblico).
- [x] Dipendenze: abilitazione automatica. Il firmwareista abilita solo i moduli che usa (es. `PGIM_SPEECH`). In `pgim_module_setup.h`, dopo l'inclusione dei setup pubblici, le dipendenze vengono forzate con `#undef` / `#define` (non `#pragma`, che è specifico del compilatore e non serve a questo) e con un `#warning` che segnala la forzatura. Dove il firmwareista ha impostato esplicitamente `PG_DISABLE` su una dipendenza, la regola la riabilita e avvisa.
- [x] Controllo Board A in `pgim_module_setup.h` (solo 28 pin): e' corretto cosi'. Il target della Board A e' il PIC18F26K22 in DIL28 (verificato sullo schema).

## Audio (bozza, vedi SPEC_PGIM_AUDIO.md)
- [ ] Decidere il formato: ADPCM IMA 4 bit (proposta) o PCM 8 bit solo per test.
- [ ] Scrivere `pgim_audio` (PWM diretto su CCPR1L/DC1B, PR2 = 63, Timer1 a 8 kHz).
- [ ] Verificare il clock SPI della flash MX25L6406 nel datasheet.
- [ ] Verificare su hardware il filtro RC (R 10 kΩ, C 3,9 nF) e il pin RC2.
- [ ] Test: tono 1 kHz, poi 20 parole intelligibili.
- [ ] Nessuna prova ancora: il PC di lavoro non ha toolchain né hardware.

## Decisioni hardware Board A (2026-11-25)
- [x] Architettura: ICD (RJ11) usato solo per caricare il bootloader sul K22. Dopo, il K50 fa da USB-seriale, reset e linea di bootloader, come un Uno.
- [x] K50 RC4 (pin 6) pilota il reset, attivo alto: RC4 -> R31 1 kΩ -> REMOTE_RESET, con R32 10 kΩ verso GND. Disegnato in WePIC/2026/...-modificato.kicad_sch; ERC e PCB da fare.
- [x] Linea bootloader (deciso 2026-11-25): PORTB4, gia' cablata tra K50 RB4 (pin 13) e K22 RB4 (pin 25). Condivisa con DIGITAL1 pin 5: fuori dalla programmazione il K50 la tiene in ingresso. Scartato RC5 -> RB2 (RB2 pilota un LED). R33 1 kOhm in serie, solo sul ramo K50 (rete K50_RB4). Note di progetto aggiunte allo schema.
- [x] Schema 1.1 verificato con la netlist del 2026-11-25 01:38: R31, R32, R33 e le reti K50_RESET, REMOTE_RESET, K50_RB4, PORTB4 corrispondono al progetto; nessun'altra rete e' cambiata (64 -> 67 componenti). PCB ancora da aggiornare.
- [x] Deciso 2026-11-25: il K50 sara' un PIC18F14K50 (non LF), alimentato a 5V. Da fare: correggere nello schema il campo Value e MPN di U$5 (oggi PIC18LF14K50-I/SO) e la nota 'DA VERIFICARE'.

## Verifiche schema Board A (WePIC/BoardA, 2026-11-24)
- [x] Clock target: il 26K22 usa il cristallo da 16 MHz (Q1). Il 12 MHz (Q2) è del 14K50 (USB). Specifica audio corretta a 16 MHz.
- [x] (superato dalla decisione del 2026-11-25: nessun LVP dal K50) LVP non cablato: il 14K50 non ha collegamenti a PGC/PGD/PGM/MCLR del 26K22. La programmazione del 26K22 passa solo dal RJ11 (ICD): RB6 = PGC, RB7 = PGD, MCLR.
- [x] (risolto: LVP spento nei fuse del K22) PGM (RB5) del 26K22 non collegato. Se LVP è abilitato nei fuse, il chip può entrare in LVP per errore: disabilitare LVP o mettere PGM a massa con resistenza.
- [ ] Le linee PGC/PGD del RJ11 sono sul bus PORTB6/PORTB7, che va anche all'header DIGITAL1 (pin 7 e 8). Una shield su quei pin disturba la programmazione.
- [ ] Livelli: con JP1 su 3V3 il K50 a 5V pilota direttamente RB4 e RC7 del 26K22 (RC6 invece e' uscita del K22). REMOTE_RESET non ha il problema: entra in U3, a 5V.
- [ ] Il 14K50 sembra il ponte USB-seriale verso il 26K22 (RB5 e RB7 del 14K50 sulle reti PORTC6 e PORTC7, cioè RC6 e RC7 del 26K22). È il candidato per il caricamento della flash (percorso B).
- [ ] Reset: U3 (OR) unisce PUSH_RESET e REMOTE_RESET, U1 (AND) comanda T2 che porta _MCLR a massa. D1 (8V2) e T1 rilevano la Vpp dell'ICD e, tramite U1, impediscono a T2 di cortocircuitarla.
- [ ] Disaccoppiamento: sul 26K22 c'è C12 (100 nF); il VDD del 14K50 ha C4 (100 nF). Verificare se basta per il 26K22.

- [ ] Sleep del K50 comandato dal K22 (richiesta 2026-11-25): proposta = comando sulla seriale (PORTC6), risveglio con un byte (interrupt-on-change su RB5 del K50, da verificare nel datasheet). Il K50 rifiuta lo sleep se l'USB e' configurato. Nessuna modifica hardware prevista.
- [ ] Collegamento K50-K22 e bootloader nostro: bozza in SPEC_BOARD_A_LINK.md (applicazione su GCP, download con frame minimale e CRC-32). Punti aperti elencati in sez. 6.
- [ ] Adattatore ICD per il K50 (netlist 2026-11-25): mini-USB-B -> RJ11 ICD. USB1 VBUS -> RJ11 pin 2 (VDD); USB2 D- -> pin 5 (PGC, RA1); USB3 D+ -> pin 4 (PGD, RA0); USB4 ID -> pin 1 (MCLR, via R8 100 Ohm, pull-up R7 10k); USB5 GND -> pin 3; RJ11 pin 6 non collegato. Alimentare la scheda a parte (il programmatore solo in lettura di VDD).
- [x] Aggiornamento del K50 da USB: con il nucleo proprio e lo stesso frame del K22 (non il bootloader HID di Microchip). Il nucleo si cambia solo con l'ICD.
- [x] K50 (deciso 2026-11-25): nucleo nella zona di reset (pila USB CDC, scrittura flash, CRC-32) con tabella di servizi, e applicazione sopra. Dettagli in SPEC_BOARD_A_LINK.md, sez. 5. Da misurare: dimensione del nucleo e RAM libera. Licenza MLA e GPL da controllare.

## Lista prima di far stampare la scheda (Board A, 2026-11-25)
Sullo schema e sul PCB si spendono soldi: ogni voce va chiusa con un controllo, non con un'ipotesi.

Schema (KiCad, cartella 1.1)
- [x] `REMOTE_RESET` pilotato dal K50 RC4 tramite R31 (1 kOhm), con R32 (10 kOhm) a massa. Netlist del 2026-11-25 01:38 verificata.
- [x] `PORTB4` con R33 (1 kOhm) sul solo ramo del K50. Verificato nella stessa netlist.
- [ ] K50 = PIC18F14K50, non LF: correggere Value e MPN di U$5 e la nota "DA VERIFICARE". Leggere la sigla sul componente che si ordina.
- [ ] Pad o ponticello per l'ingresso nel bootloader del K50, su un pin libero (RB6, RC3, RC5, RC6, RC7).
- [ ] Aletta di IC6 a `+3V3`, dopo la verifica sul datasheet del REG1117.
- [ ] `PWR_FLAG` su +5V, GND, +3V3 e VCC; "X" sui pin liberi; ERC senza errori veri.
- [ ] Attivare il controllo ERC "etichetta globale una sola volta" e rilanciare.
- [ ] Connettore USB: mini-B (footprint attuale) o micro-B; presa con linguette passanti.
- [ ] JP1 su 3V3: il K50 a 5V pilota RB4 e RC7 del K22. Decidere se limitare JP1 a 5V o adattare i livelli.
- [x] Deciso: LVP spento nei fuse del K22, RB5 resta I/O.
- [ ] PGC e PGD del RJ11 sono anche su DIGITAL1 pin 7 e 8: accettare, o aggiungere un jumper di isolamento.
- [ ] Disaccoppiamento del K22: oggi solo C12 (100 nF). Valutare un secondo condensatore vicino a VDD e VSS.
- [ ] LED di alimentazione (circa 3 mA ciascuno): jumper o resistenza maggiore, se conta il consumo.

PCB
- [ ] Aggiornare il PCB dallo schema (R31, R32, R33) e togliere la pista tra K50 RB4 e `PORTB4`; DRC senza errori.
- [ ] R31 e R33 vicino al K50, R32 vicino a U3.
- [ ] Controllare i footprint (R0805, presa USB, RJ11) con i componenti scelti.
- [ ] Nota serigrafata o nella documentazione: la scheda ha la forma dell'Uno, ma SPI e seriale non sono sulle posizioni dell'Uno.

Da misurare o leggere prima di ordinare
- [ ] Flash e RAM del K50 con la pila USB CDC.
- [ ] Datasheet del K50: pin dell'EUSART e interrupt-on-change su RB5. Datasheet del K22: blocco di avvio e RB4 analogico dopo il reset.
- [ ] Cavetto ICD: spina 6P6C, spina mini-B o micro-B, 1 kOhm sul filo VDD; continuità con il tester prima dell'uso.
- [ ] Lista componenti con i codici e la disponibilità del K22 in DIL28 e del K50 in SOIC20.

Flash e audio (richiesta 2026-11-25; la netlist 1.1 non ha ne' flash ne' filtro audio)
- [x] Deciso 2026-11-25: flash e audio stanno su una shield audio in forma Uno, non sulla Board A. La shield ha: flash MX25L6406 a 3,3 V con traslatori di livello (il pin IOREF dell'header POWER e' collegato a VCC), filtro RC del PWM (meglio del secondo ordine), amplificatore mono, altoparlante, volume ed eventuale jack. Pin della Board A usati: SCK RC3 (DIGITAL2 pin 10), SDI RC4 (pin 9), SDO RC5 (pin 4), PWM RC2 (pin 3); CS da scegliere.
- [ ] Flash MX25L6406: a memoria e' una parte a 3,3 V (2,7-3,6 V), da verificare sul datasheet. Con JP1 su 5V il K22 la pilota a 5V: alimentarla da +3V3 e adattare i livelli, oppure bloccare VCC a 3,3 V.
- [ ] SPI del K22: RC3 (SCK, DIGITAL2 pin 10), RC4 (SDI, pin 9), RC5 (SDO, pin 4). Serve un pin di CS: nessun pin del K22 e' libero, quindi va preso da un pin di header (per esempio RC0 o RC1).
- [ ] Filtro RC del PWM (R 10 kOhm, C 3,9 nF, taglio circa 4 kHz): il PWM e' RC2, sull'header DIGITAL2 pin 3. Il filtro non va sulla stessa rete senza jumper, perche' carica il pin della shield.
- [ ] Amplificatore e altoparlante: scegliere il componente e l'alimentazione (5V).
- [ ] Shield audio: scegliere l'amplificatore (a memoria un mono class-D da 5 V tipo PAM8302, oppure un LM386), il montaggio dell'altoparlante e se mettere un jack con contatto di esclusione. Nella shield la flash si carica dal K22 (modulo pgim_flash_loader, percorso B).
- [ ] Shield impilate (domanda 2026-11-25): servono header passanti sulle shield. Fare una tabella di assegnazione dei pin della Board A, con i pin riservati (RB4 download, RB5 PGM, RB6 e RB7 ICD, RC6 e RC7 seriale col K50) e quelli gia' occupati da pulsanti e LED (RB0-RB3). Un solo MSSP: SPI e I2C non insieme. Verificare il budget di corrente del REG1117 e il filtro audio isolato con un jumper.

Domande di Corrado (2026-11-25)
- [x] Deciso 2026-11-25: programmazione con bootloader su entrambi i chip (strada A). Nessun collegamento K50 -> K22 su PGM, PGC e PGD, nessun LVP e nessun VPP da K50. L'ICD (RJ11) serve solo al primo caricamento del bootloader e come recupero.
- [x] Conseguenza: fuse del K22 con LVP spento (RB5 resta un normale I/O sull'header DIGITAL1 pin 6) e MCLRE attivo, da impostare con l'ICD al primo caricamento. Stessa cosa per MCLRE del K50.
- [ ] Isolamento delle linee K50-K22: 1 kOhm in serie sul lato K50 di PORTC6 e PORTC7 (R34, R35) e sulle eventuali linee di programmazione; il K50 le tiene in ingresso (alta impedenza) quando il collegamento non e' attivo.
- [ ] Decidere se le linee RC6 e RC7 del K22 sono libere per l'utente di default, con il collegamento GCP attivato a richiesta (per esempio con PORTB4 tirata bassa dal K22), oppure sempre occupate dal collegamento.
## Controllo (pgim_ctrl, 2026-11-25)
- [x] Scritti `include/pgim_ctrl.h`, `include/pgim_ctrl_setup_public.h`, `src/pgim_ctrl.c`: nucleo matrice x vettore intero (`pg_ctrl_apply`, stato feedback / MIMO) e PID intero (`pg_ctrl_pid_*`). Tutto intero, somme a 32 bit saturate.
- [x] Riferimento in PowerShell `tests/ctrl/pgim_ctrl_ref.ps1` (stessa aritmetica del C): controlli interni passati; genera `tests/ctrl/pgim_ctrl_test_vectors.h` (2 casi PID, 2 casi matrice, compreso un caso ai limiti di int16).
- [ ] NON COMPILATO, NON PROVATO: il C non e' mai stato visto da un compilatore. Su una macchina con gcc: comando in `tests/ctrl/pgim_ctrl_host_test.c` (deve stampare PASS). Su PIC: chiamare `pg_ctrl_selftest()` (`tests/ctrl/`) e leggere `pg_ctrl_selftest_fail` (0 = ok). Da fare su Proxima appena una sessione gira li'.
- [ ] Dopo il collaudo: aggiungere `#include "pgim_ctrl.h"` a `picgim.h` e `PGIM_CTRL` a `pgim_module_setup_public.h` (ora l'abilitazione sta in `pgim_ctrl_setup_public.h`, come per `pgim_ai_input`).
- [ ] `const __rom` sui puntatori alle tabelle copia lo stile di `pgim_ai_net`: verificare con XC8 che l'assegnazione dai vettori di test compili senza avvisi.
- [ ] Non ci sono: preset/bumpless transfer, derivata filtrata, limite di velocita' dell'uscita, osservatore di stato, progetto di K (LQR/identificazione, sarebbe lato Gim). Aggiungere solo quando c'e' un sistema che li chiede.
- [ ] Le gain del PID sono in RAM e le scale sono scelte da chi chiama (`shift` 0..15). Nessuna guida alla taratura scritta.
## Abilitazione dei moduli e prova con tutto disabilitato (deciso 2026-11-25)
Regola per ogni modulo nuovo: va cablato per intero, non solo scritto. Non fatto per `pgim_ctrl` (e nemmeno per `pgim_ai_input` / `pgim_ai_net`): da fare, non ancora autorizzato dall'utente a farlo adesso.
- [ ] `pgim_module_setup_public.h`: la riga `#define PGIM_xxx PG_DISABLE` che l'utente modifica.
- [ ] `pgim_module_setup.h`: `#include` del `*_setup_public.h` del modulo.
- [ ] `picgim.h` (blocchi intorno alla riga 898): `#undef`/`#define` per le dipendenze e `#include "pgim_xxx.h"` sotto `#if ( PGIM_xxx == PG_ENABLE )`.
- [ ] Spostare `PGIM_CTRL` e `PGIM_AI_INPUT` fuori dai loro `*_setup_public.h` (oggi sono definiti li' e quindi sempre attivi) verso `pgim_module_setup_public.h`.
- [ ] Applicare lo stesso controllo agli altri moduli gia' presenti, per vedere se ne manca qualcuno.
- [ ] Prova di compilazione per OGNI modulo: (a) tutti i moduli `PG_DISABLE` deve compilare e linkare; (b) ogni modulo abilitato da solo deve compilare; (c) con il modulo disabilitato il suo `.c` non deve produrre codice ne' dati (confrontare la mappa/size del linker, o `xc8 --summary`, con e senza il modulo). Verificare che le tabelle `static const` dei header generati (es. `pgim_ai_model.h`, vettori di test) non finiscano nell'immagine quando il modulo e' spento.
- [ ] Scrivere questa prova come script ripetibile (un giro per modulo) da lanciare dove c'e' XC8, cioe' su Proxima.
## Configuratore in Gim e pgim_config.h (ticket #33, deciso 2026-11-25)
Specifica: `SPEC_PGIM_CONFIG.md` (bozza). Nessun codice scritto. Tutto da compilare e provare su Proxima.
- [ ] Sezione nuova in `SYNC/COMM_CONTRACT.md` (copie identiche nei due repository): file `pgim_config.h`, schema, chi possiede cosa.
- [ ] PicGIM: `pgim_config.h` di serie (`PGIM_CONFIG_GENERATED PG_NO`); controllo di `PGIM_CONFIG_SCHEMA`.
- [ ] PicGIM: nei `*_setup_public.h` ogni `#define` diventa `#ifndef NOME ... #endif` (script, da rivedere; verificare i file con logica `#if` interna).
- [ ] PicGIM: percorso rapido in `pgim_module_setup.h` (salta i controlli di dipendenza, tiene i `#error` sui conflitti, `PGIM_CONFIG_PARANOID`).
- [ ] PicGIM: abilitazione automatica delle dipendenze sul percorso a mano (`#undef`/`#define` + `#warning`, decisione del 24/11): oggi in `pgim_module_setup.h` ci sono zero `#undef`.
- [ ] PicGIM: `pgim_i2c_setup_public.h` non e' incluso da nessun file: chiarire.
- [ ] `picgim_modules.conf` (formato `.conf` di Gim): 29 moduli con dipendenze, conflitti, opzioni, costi; controllo automatico di coerenza con i file pubblici. Verificare che le tabelle di RAM/programma in `pgim_defines.h` siano attuali.
- [ ] Gim: comandi della shell (`use`, `add module`, `remove module`, `set`, `set projectname`, `show configuration`, `status`, `check`, `why`, `help`, `load`/`save`, `export configuration`, `load project`/`save project`). Niente domande interattive.
- [ ] Gim: `.project` come Gkdp con `gim_gkdp_obj` (`set_manual` + `add`): da provare.
- [ ] Decidere: `.conf` completo o solo del progetto dentro il `.project` (proposta: completo); cosa fare dell'header vecchio quando il progetto torna incompleto.
- [ ] Opzionali: `scan <cartella>`, completamento con Tab, interfaccia grafica in GimUI.

## Tempo di sistema (richiesto dall'utente, 2026-11-27)
- [ ] Aggiungere `millis()`: contatore a 32 bit dei millisecondi dall'accensione, come Arduino. Aggiornato da un interrupt di timer del PIC (Timer0 o Timer1, a 1 ms o a una base che divide bene), letto in modo sicuro (disabilitando l'interrupt per la lettura su 32 bit). Torna a zero dopo circa 49 giorni: i confronti devono usare la differenza (`millis() - t0`), non `>`.
- [ ] Da decidere: quale timer e quale frequenza per il clock di serie (`PG_CLOCK_HZ` in `pgim_config.h`); da verificare con XC8 sul 18F4620 (simulatore o scheda).
