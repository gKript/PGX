# CLAUDE.md - PicGim

## Avvio di sessione (da fare)
- Creare un file di stato del progetto (per esempio `SYNC\HANDOFF.md`: stato, regole, passi per riprendere) e uno script di riepilogo (per esempio `scripts\inizio_sessione.ps1`), adattando quello di Gim (`E:\GitHub Asy\Gim\scripts\inizio_sessione.ps1`) ai file di questo progetto.
- Aggiungere in `.claude\settings.json` un hook `SessionStart` che lancia lo script, come in `E:\GitHub Asy\Gim\.claude\settings.json`.
- Controllare che l'hook esista a ogni PC: il file non è in git, va copiato con la cartella.

## Uso dell'advisor (skill /gestione-advisor)
- Per tutti i progetti: usare la skill `/gestione-advisor` per decidere quando chiamare il modello più capace (advisor).
- Chiamare l'advisor solo per: pianificazione di una feature che tocca più file o l'architettura core; stallo dopo 2 tentativi falliti con esito verificato; validazione prima di consolidare modifiche alla logica principale.
- Massimo 1 chiamata per fase di pianificazione e 1 per ogni stallo distinto. Per lavoro ripetitivo, build, test e check: non chiamarlo.
- Annotare in una riga la decisione presa, per non richiederla due volte.

