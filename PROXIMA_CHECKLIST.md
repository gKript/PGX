# Proxima, giovedì 2026-11-26: cosa compilare e provare

Scritta il 2026-11-25 sul PC di lavoro, che non ha compilatore. Serve a una sessione Claude che parte su Proxima senza aver visto la conversazione. **Tutto il codice elencato nelle sezioni A-E è stato scritto senza mai essere compilato.** Le sezioni F e G sono piani, non richieste: l'utente decide.

## 0. Prima di iniziare
- Leggere questo file, `TODO_PICGIM.md`, `..\Gim\SYNC\TODO_GIM.md` (voci "NON COMPILATO") e la memoria "proxima-test-pending".
- Annotare cosa c'è su Proxima: gcc o MinGW, CMake, Ninja, XC8 (versione), picsim e/o gpsim. Lo SYNC_LOG del 2026-11-21 cita XC8 + gpsim su PIC18F4620; l'utente dice che su Proxima c'è picsim. Verificare quale.
- Non committare e non pubblicare nulla senza che l'utente lo chieda.

## A. `pgim_ctrl` (matrice x vettore e PID interi) - subito, pochi minuti
File: `PicGIM_Sources\PicGIM\include\pgim_ctrl.h`, `pgim_ctrl_setup_public.h`, `src\pgim_ctrl.c`; prove in `tests\ctrl\`.
1. Su PC, dalla cartella `PicGim`:
   `gcc -std=c99 -Wall -Wextra -DPG_CTRL_HOST -Itests/ctrl -IPicGIM_Sources/PicGIM/include tests/ctrl/pgim_ctrl_host_test.c tests/ctrl/pgim_ctrl_selftest.c PicGIM_Sources/PicGIM/src/pgim_ctrl.c -o ctrl_test`
   Atteso: nessun avviso e `PASS`. In caso di `FAIL 0x....`: il codice dice quale caso (formato in `tests\ctrl\pgim_ctrl_selftest.h`).
2. I vettori (`pgim_ctrl_test_vectors.h`) li ha generati il riferimento `pgim_ctrl_ref.ps1` (PowerShell). Se C e vettori differiscono, rifare il conto a mano per capire chi ha torto prima di cambiare qualcosa.
3. XC8 per PIC18F4620 (e per il target PIC18F26K22 se la toolchain lo gestisce): compilare `pgim_ctrl.c` e `pgim_ctrl_selftest.c` senza avvisi, in particolare sull'assegnazione dai vettori ai puntatori `const __rom`. Poi in simulatore: `pg_ctrl_selftest()` deve dare `PG_OK` e `pg_ctrl_selftest_fail` valere 0.

## B. Inferenza AI (`pgim_ai_input`, `pgim_ai_net`)
1. Compilare `pgim_ai_input.c` e `pgim_ai_net.c` con XC8 sul modello corrente (`include\pgim_ai_model.h`, generato il 2026-11-22: rete 8-8-3, 16 vettori, precisione float 0,9556 e intera 0,9467).
2. Ripetere il test gpsim (o picsim) 16/16 su quel header: riproduce `PG_AI_TEST_SCORES` e `PG_AI_TEST_CLASS` bit per bit. Il test 16/16 del 2026-11-21 era sul modello precedente (voce aperta in `TODO_PICGIM.md`).

## C. Compilazione con XC8 V4.00 dei moduli modificati
CRC-32 del GCP, `pgim_ai_input`, `pgim_ai_net` (voce di `TODO_PICGIM.md`). Annotare gli avvisi, e se `rom` o `__rom` vanno bene con questa versione.

### C bis. File MCU (`include\pgim_mcu\`), modifiche del 2026-11-25, mai compilate
- `pgim_18f4520_public.h`: la guardia puntava a `_PGIM_18F2320_PRIVATE_H_` (copia-incolla), ora `_PGIM_18F4520_PRIVATE_H_`. Prima i fuse del 4520 non venivano mai applicati: compilare un progetto 4520 e controllare che i `#pragma config` ora agiscano (e che non emergano conflitti prima nascosti).
- `pgim_18f2320.h`: aggiunto il blocco `PG_DOXYGEN` / `PGIM_ALL_MODULES_DISABLED` come nel 4550. Compilare 2320 con tutto disabilitato.
- `pgim_18f4553.h`: tolto il suffisso `4553` dai `#define` nei blocchi `\code` (solo documentazione).
- Aperti, da fare con gli header XC8 veri:
  - `pgim_18f14k22.h` e `pgim_18f87k22.h` sono copie di una variante 4620/87K22: `PG_PIN_NUMBER 80`, RAM 4096 e EEPROM 1024 nel 14K22 (che ha 20 pin, 512 B, 256 B), niente `PG_HW_PIN_*`, catalogo fuse da 34 voci non corrispondente ai 55 `#pragma config` del public (33 senza descrizione), riga `#pragma config OSC = INTIO2` in `pgim_18f14k22.h:68`, chiusura `#endif /* _PGIM_18F4620_PRIVATE_H_ */` alla riga 147.
  - `pgim_18f97j60.h`: niente `PG_HW_PIN_*`, nel catalogo mancano `FOSC` e `FOSC2`.
  - Nomi non uniformi: `PG_SPI_SDI_TRIS` / `_1_TRIS` / `SDI2_TRIS` (97J60 usa un altro schema). Prima di rinominarli cercare gli usi nei moduli.
  - Il 14K50 (U$5) non ha un file `pgim_mcu`. Un chip completo richiede: `pgim_18fXXXX.h`, `pgim_18fXXXX_public.h`, due rami in `include\pgim_ezfuse.h` (`__18FXXXX`, più il `\subpage` della documentazione), un blocco `PGIM_P18FXXXX` in `src\pgim_int_osc.c`. Il `.lkr` non serve a XC8.
  - 14K50, bozza del 2026-11-25 mai compilata: `pgim_18f14k50.h`, `pgim_18f14k50_public.h`, ramo `__18F14K50` in `pgim_ezfuse.h`, blocco `PGIM_P18F14K50` in `pgim_int_osc.c`. I fuse del public vengono da un testo fornito dall'utente (nomi: `CPUDIV`, `USBDIV`, `FOSC`, `PLLEN`, `PCLKEN`, `FCMEN`, `IESO`, `PWRTEN`, `BOREN`, `BORV`, `WDTEN`, `WDTPS`, `MCLRE`, `HFOFST`, `STVREN`, `LVP`, `BBSIZ`, `DEBUG`, `CP0/1/B/D`, `WRT0/1/B/C/D`, `EBTR0/1/B`): confrontarli con `pic18f14k50.h` di XC8, in particolare `FOSC = HS` e `FOSC = IRC` (privato), `BOREN = SBORDIS`, e che `PLLEN`/`PCLKEN` esistano davvero. Da verificare giovedì: SDO su RC7 e SS su RC6, pin INT0..2 (non nel pinout ricevuto), `PG_CLOCK 16000000` con IRCF=111 senza PLL, `OSCCON` e `SCS1` come nel 14K22, mancano la pagina Doxygen `MCU_PIC18F14K50` e il `\subpage` nell'elenco.
  - `pgim_ezfuse.h` non ha nessun ramo per 14K22 e 87K22: oggi non sono selezionabili (cadono in `MCU NOT SUPPORTED BY PICGIM`). Da aggiungere quando i loro header sono corretti.
  - `pgim_ezfuse.h` include `pgim_18f97J60.h` con la J maiuscola (il file si chiama `pgim_18f97j60.h`): su Windows non dà problemi, su Linux sì.
  - Fatto il 2026-11-25, non compilato: `PG_HW_PIN_*` scritti in `pgim_18f87k22.h` (TQFP 80) e `pgim_18f97j60.h` (TQFP 100) dalle figure dei datasheet; corretti i `TRIS` sbagliati (87K22: `TRISAbits.TRISF7`, `TRISCbits.TRISD4/5/6`, `TRISAbits.TRISD7` ora su F/D; 97J60: SS1 su RF7, SPI2 e I2C2 su RD4..RD7, prima copie di SPI1 su RC), chiusura `#endif` dell'87K22 corretta. Restano: la documentazione Doxygen in coda all'87K22 parla ancora del 4620; 97J60 non ha i `TRIS` della seconda seriale (RG1/RG2); i nomi `_1_`/`_2_` e `2` sono ancora diversi tra 87K22 e 97J60.
  - `PG_MAX_RAM` del 4620 a 3986: controllare sul datasheet (potrebbe essere 3968).

## D. Abilitazione e disabilitazione dei moduli
Voce "Abilitazione dei moduli e prova con tutto disabilitato" di `TODO_PICGIM.md`:
1. tutti i moduli `PG_DISABLE`: deve compilare e linkare;
2. ogni modulo abilitato da solo: deve compilare;
3. con un modulo disabilitato non deve restare codice né dati (confrontare la mappa del linker o `xc8 --summary` con e senza); controllare anche le tabelle `static const` dei vettori di test e del modello.
Ideale: scriverla come script ripetibile, un giro per modulo. `pgim_ctrl`, `pgim_ai_input`, `pgim_ai_net` non sono ancora cablati nell'elenco dei 29 interruttori: restano fuori da questa prova finché non lo sono.

## E. Gim
- Compilare le modifiche che le note di Gim segnano come non compilate (voci "NON COMPILATO" di `..\Gim\SYNC\TODO_GIM.md`): MinGW, CMake, Ninja, oppure `gkmake` secondo il `CLAUDE.md` di Gim.
- Rigenerare il modello con `gimaitrain` (parametri del SYNC_LOG: `--out-bits 8 --hidden 8 --seed 1` sul dataset di riferimento) e controllare che l'header sia identico a quello di PicGIM.

## F. Se avanza tempo: codice da scrivere e provare nello stesso giro
Sono piani, non richieste. In ordine di piccolezza e utilità; ognuno con il suo test.
1. Database di Gim: `update` e `delete`, poi importazione ed esportazione CSV (`..\Gim\SYNC\TODO_GIM.md`, sezione "Database"). Regola: classi di Gim, `.conf` esistenti che si caricano come prima.
2. PicGIM: `pgim_config.h` di serie, guardie `#ifndef` nei `*_setup_public.h`, salto dei controlli (`SPEC_PGIM_CONFIG.md`, sezione 3).
3. Traccia opzionale nel simulatore intero del trainer.
4. Prime righe della shell di Gim per il configuratore (`use`, `add module`, `show`, `export configuration`).

## H. Changelog da git (Gim e PicGIM)
L'utente vuole un changelog ricavato dalla storia git. Lavoro da fare su Proxima (git installato), con la cartella di lavoro `E:\GitHub Asy\tmp_diff` (fuori dai repository):
1. Da `Gim`: `git log --stat master..windows-port > tmp_diff\Gim_log_stat.txt` (13 commit, 167 file; il ramo checked out è `windows-port`). Da `PicGim`: `git log --stat -3 > tmp_diff\PicGim_log_stat.txt`. Se serve il diff: `git format-patch master..windows-port -o tmp_diff\Gim_patch`.
2. Leggere i messaggi completi e i file, non solo i titoli: i commit `3803ec3` («Serial and Raspberry GPIO classes, gkfp progress, gimstat tests, AI trainer in C++») e `986b582` («gimstat threads, Gim log header...») contengono molti lavori ciascuno. L'utente cita come mancanti nel primo riassunto: gimstat, gkdp, gkfp, DB, gimshell, tokenizer del kvalue.
3. Scrivere il changelog raggruppato (Novità, Correzioni, Documentazione) con una voce per lavoro. NON includere `SYNC` (è un metodo di lavoro dell'utente, non una funzione del progetto) né i dettagli interni di coordinamento Gim-PicGIM.
   **Correzione (verificata confrontando gli hash con l'indice git):** quei lavori in buona parte NON sono committati. 27 file tracciati di Gim sono modificati rispetto all'indice, tra cui `gkdp.cc`, `gkfp.cc`, `gimstat.cc`, `gim_shell/main.cc`, `gkmake/main.cc`, `gim_kvalue.cc`, `gim_log.cc`, `gim_thread.cc`, `gim_gkp_cryptography`. Il solo `git log` li perde: usare anche `git status` e `git diff HEAD`.
   **Mai `git add .` in Gim:** in `test/pdf` ci sono PDF personali e in `test/` file da 2 GB, non tracciati.
4. Le modifiche non committate (i 27 file sopra, Doxygen moderno, TODO, tutto il lavoro MCU del 2026-11-25 e il prototipo `GimUI\proto_chip.html`) non sono in nessun commit: proporre i commit, uno per area, con messaggi che dicano cosa è provato e cosa no. Il push solo se l'utente lo dice.
Storia di `master`: 88 commit dal 2017-12-13 al 2020-07-25, non toccata da questo lavoro. Repository: github.com/gKript/Gim e github.com/gKript/PicGIM (pubblici).

## G. Esiti
Alla fine aggiornare `TODO_PICGIM.md`, `SYNC\SYNC_LOG.md` (solo i cambi che toccano il contratto, copia identica nei due repository) e la memoria. Dire all'utente cosa è passato, cosa no e cosa non è stato provato.
