Test del driver USART (include/pgx_usart.h) su PIC18F4620, con XC8 e gpsim.

Cosa prova
  Il programma pgx_usart_loop_test.c scrive 14 caratteri (0123456789ABCD) con WriteUSART,
  li legge di nuovo con DataRdyUSART/ReadUSART e conta le differenze.
  Il loopback (RC6 TX collegato a RC7 RX) e' fatto dallo script loop_back.stc in gpsim.

Build (XC8 V4.00, da questa cartella)
  xc8-cc -mcpu=18F4620 -mdfp=<cartella del DFP>/xc8 -I ..\..\PicGIMX_Sources\PicGIMX\include -o pgx_usart_loop_test.hex -Wl,-Map=pgx_usart_loop_test.map pgx_usart_loop_test.c

Esecuzione (gpsim 0.32.1)
  gpsim -i -p p18f4620 -c loop_back.stc

Risultato atteso
  Nel dump della RAM, all'indirizzo 0x0A..0x0D (vedi il .map):
    0x0A timeouts = 0    0x0B rx_count = 14    0x0C errors = 0    0x0D done = 1
  Controllo negativo: lo stesso programma senza il loopback (senza la riga 'attach') da' timeout
  alla prima lettura e non arriva al termine.

Limiti
  E' un test del driver e dei registri, in simulazione. Non prova il protocollo GCP, ne' il
  comportamento della seriale su hardware reale (baud rate vero, livelli di tensione).
