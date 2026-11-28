/*	Loopback test of pgx_usart.h on PIC18F4620 (XC8), for gpsim.

	gpsim script: loop_back.stc ties RC6 (TX) to RC7 (RX). The program sends the 14 characters of msg[],
	reads each one back and counts the differences.

	Results, in the variables below (read them with the dump of gpsim, see README.txt):
		test_done      1 when the test is finished
		test_errors    number of characters that came back different (0 = ok)
		test_rx_count  number of characters received
		test_timeouts  number of times the receive wait gave up (0 = ok)
*/

#include <xc.h>
#include "pgx_usart.h"

#pragma config OSC = INTIO67, WDT = OFF, LVP = OFF, BOREN = OFF

#define TEST_LEN			14
#define RX_WAIT_LOOPS		60000U		//!< upper bound of the receive wait: no infinite loop if nothing comes back

static const char msg[ TEST_LEN ] = "0123456789ABCD";

volatile unsigned char test_done = 0;
volatile unsigned char test_errors = 0;
volatile unsigned char test_rx_count = 0;
volatile unsigned char test_timeouts = 0;

void main( void ) {
	unsigned char i;
	unsigned int  wait;
	char          c;

	TRISCbits.TRISC6 = 0;		//TX output
	TRISCbits.TRISC7 = 1;		//RX input

	OpenUSART( USART_ASYNCH_MODE | USART_EIGHT_BIT | USART_CONT_RX | USART_BRGH_HIGH, 25 );	//about 9600 baud at 4 MHz

	for( i = 0 ; i < TEST_LEN ; i++ ) {
		while( BusyUSART() );
		WriteUSART( msg[ i ] );

		wait = 0;
		while( ( ! DataRdyUSART() ) && ( wait < RX_WAIT_LOOPS ) )
			wait++;
		if( ! DataRdyUSART() ) {
			test_timeouts++;
			continue;
		}
		c = ReadUSART();
		test_rx_count++;
		if( c != msg[ i ] )
			test_errors++;
	}

	CloseUSART();
	test_done = 1;
	for( ;; ) {
	}
}
