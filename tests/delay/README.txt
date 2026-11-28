Delay timing test (pgx_caldelay.c, XC8, PIC18F4620 at 40 MHz = Fcy 10 MHz)

Build (from the repository root; adjust the XC8 and DFP folders to the PC):
  xc8-cc -mcpu=18F4620 -mdfp=<dfp>/xc8 -IPicGIMX_Sources/PicGIMX/include -o dt.elf \
         tests/delay/pgx_delay_test.c PicGIMX_Sources/PicGIMX/src/pgx_caldelay.c -Wl,-Map=dt.map

Run in gpsim: look up _mark0.._mark3 in dt.map, then in a gpsim script
  load s dt.hex
  break e <_mark0>   (and the same for _mark1, _mark2, _mark3)
  run   (four times)
The cycle counter printed at each break is the time: the difference between two markers is the delay.

Result, 2026-11-28 (cycles, 10000 = 1 ms):
  pgx_delay_msec( 10 )    100105     (+0.10 %)
  pgx_delay_usec( 1000 )   11035     (+10.35 %, never shorter: the loop costs about 8 cycles per round)
  pgx_delay_sec( 1 )    10011036     (+0.11 %)
Before this change the delays used a calibration (pgx_delay_NinstusCalc) that nobody called: the lengths
depended on the clock by chance.
