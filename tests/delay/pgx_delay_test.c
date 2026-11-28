/*	Timing test of the delay functions (pgx_caldelay.c) on PIC18F4620 (XC8), for gpsim.

	The program calls the delay functions between four empty marker functions. gpsim stops at each marker and
	prints the cycle counter: the difference between two markers is the length of the delay, in instruction
	cycles. Fcy = PGX_CLOCK_HZ / 4 (default 40 MHz: Fcy = 10 MHz, so 10000 cycles = 1 ms).
	Run: see README.txt.
*/

#include "pgx.h"

#pragma config OSC = INTIO67, WDT = OFF, LVP = OFF, BOREN = OFF

void __attribute__((noinline)) mark0( void ) { NOP(); }
void __attribute__((noinline)) mark1( void ) { NOP(); }
void __attribute__((noinline)) mark2( void ) { NOP(); }
void __attribute__((noinline)) mark3( void ) { NOP(); }

void main( void ) {
	mark0();
	pgx_delay_msec( 10 );		//expected: 100000 cycles at 40 MHz
	mark1();
	pgx_delay_usec( 1000 );		//expected: 10000 cycles + loop overhead
	mark2();
	pgx_delay_sec( 1 );			//expected: 10000000 cycles
	mark3();
	for( ;; ) {
	}
}
