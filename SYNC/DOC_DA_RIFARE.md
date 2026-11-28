# Documentazione PicGIM: da rifare con il tema di Gim

Scritto da: sessione Claude che lavora su Gim (`i:\GitHub Asy\Gim`), su richiesta dell'utente, 2026-11-27.
Stato: da fare. Non committare: prima l'utente vuole vedere le pagine.

Obiettivo: la documentazione di PicGIM (`PicGIM_Documentation`) deve avere lo stesso aspetto di quella di Gim.

## 1. File da prendere da `Gim\documentation`
- `gim_modern.css`: il tema. Palette "gKript modern" (predefinita) e "gKript blue". Va in `HTML_EXTRA_STYLESHEET`.
- `gim_palette.js`: il selettore delle palette nella barra in alto. Va in `HTML_EXTRA_FILES`.
- `gim_footer_modern.html`: piè di pagina che carica lo script del selettore. Va in `HTML_FOOTER`.
- `make_doc_modern.bat`: script di generazione, da usare con `gkmake -d`.

## 2. Impostazioni del Doxyfile
- `HTML_COLORSTYLE = LIGHT`: niente pulsante chiaro/scuro, le palette sono entrambe scure.
- `HTML_EXTRA_STYLESHEET = gim_modern.css`
- `HTML_EXTRA_FILES = gim_palette.js`
- `HTML_FOOTER = gim_footer_modern.html`
- `PROJECT_LOGO`: logo di 420x127 px. In Gim si usa il logo del sito, `gkript_logo_site.png`, mostrato al 75%. Chiedere all'utente se per PicGIM vuole lo stesso logo.

## 3. Già risolto in Gim (non ripeterlo a mano)
- Il tema stock di Doxygen scrive molti colori fissi in bianco e nero. Le regole di `gim_modern.css` li sovrascrivono: non togliere le sezioni "readability", "round 2" e "round 3" in fondo al file.
- Ogni box ha un colore: todo e note azzurri, warning giallo, exception come note. Le regole sono in fondo al file.
- La lista "Todo" non deve avere un box che racchiude tutto: la regola `dl.reflist` lo toglie.
- Le tabelle markdown hanno l'intestazione colorata con la palette e linee visibili.
- Il selettore delle palette è posizionato in valore assoluto a 200 px dal bordo destro della barra del titolo. Se il logo di PicGIM è più largo, va ricontrollata la posizione.

## 4. Come verificare
- Generare con `gkmake -d` e leggere il log: il codice di uscita non basta.
- Aprire nel browser: la pagina principale, una classe con un warning, la Todo List, una pagina con exception, una tabella markdown, il pannello di destra su più pagine.
- Mostrare le pagine all'utente prima di committare.

## 5. Dove sta ogni cosa in Gim (per non ripensarci)
Riferimenti in `Gim\documentation\gim_modern.css` (righe 2026-11-27):
- riga 11: `palettes`. Le due palette: `:root, html[data-palette="modern"]` (riga 12, predefinita) e `html[data-palette="blue"]` (riga 97). Le variabili sono le stesse per tutte e due (una per ruolo: sfondo, titolo, menu, box, codice, tabelle).
- riga 198 `header`, 251 `top menu`, 290 `page title strip`, 303 `content`, 323 `code`, 341 `tables`, 361 `table of contents card`, 367 `blockquotes and notes`, 373 `footer`, 381 `small screens`.
- riga 451 `left navigation tree`, 477 `current page`.
- riga 516 `palette selector (gim_palette.js)`: stile dei pulsanti modern/blue.
- riga 544 `readability (both palettes)`: sovrascrive i colori bianchi e neri fissi del tema stock (`doxygen.css`). Usa `!important`: serve, il tema stock è fisso.
- riga 624 `round 2`: ricerca centrata verticalmente (riga 625), codice dentro i warning (627), gruppi senza strisce bianche (634), titoli dei membri (636), pannello destro (644), liste todo (652).
- riga 673 `round 3`: contorno "on this page" (674), numeri di riga (680), box per tipo con accento (686), `dl.section.warning` (697), tinta dei box con `color-mix` (704), tabelle markdown (719, 729).
- riga 733: note ed exception (costa gialla). Riga 742: la lista todo non è un box. Riga 750: exception arrotondata.

Doxyfile di Gim (`Gim\documentation\Doxyfile`), chiavi da copiare: `PROJECT_LOGO` (riga 53), `HTML_FOOTER` (1233), `HTML_EXTRA_STYLESHEET` (1258), `HTML_EXTRA_FILES` (1268), `HTML_COLORSTYLE = LIGHT` (1279).

Generazione: `make_doc_modern.bat` (copia i png, gif, conf, gkk, cc in `html`, poi lancia doxygen). Da `gkmake -d` sotto Windows. Attenzione: alla riga 10 il bat cerca doxygen in un percorso fisso di un altro PC (`E:\GitHub Asy\Tools portable\...`): va reso relativo o tolto. Le sezioni "section cards" (riga 413) e "GitHub tickets" (393) sono generate da `postprocess_cards.ps1` e `gen_tickets.ps1`: prenderli se servono.

## 6. Errori già fatti (da non ripetere)
- Una regola usava `var(--pg-radius)` senza definirla: quegli elementi restavano senza angoli arrotondati. Ora la variabile è definita in entrambe le palette (6 px).
- Le scatole `<dl class="section warning">` prendevano l'accento della regola generica `dl.section`: vanno scritte con `dl.section.warning`, dopo la regola generica.
- La ricerca messa in `position: relative` finiva accanto al titolo: va in `position: absolute`, a destra, centrata con `top: 50%` e `translateY(-50%)`.
- Il selettore delle palette va inserito dentro `#titlearea`, non prima della ricerca.
- Il logo centrato dal tema stock (`text-align: center` su `#projectlogo`) va messo a sinistra per allinearlo al titolo del menu.
- Le intestazioni blu delle tabelle markdown arrivano dal tema stock: vanno sovrascritte, non basta cambiare la variabile.
- La lista "Todo" aveva un box esterno che racchiudeva tutto: va tolto con `dl.reflist`.
- `gkmake -d` esce con 0 anche se doxygen fallisce: leggere il log (`GKMAKE built` e l'assenza di `failed`).
