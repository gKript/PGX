/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_usart.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers

	\file		pgx_usart.h
	\brief		EUSART driver for PicGIMX, written on the device registers (XC8). Replaces the usart.h of the C18 library.
	\attention	Not a public file. The configuration constants are bit flags: combine them with | (not with &).
				Only the calls used by PicGIMX are here (OpenUSART, CloseUSART, DataRdyUSART, ReadUSART, WriteUSART, BusyUSART).
				Not tested on hardware yet: see PicGim/TODO_PICGIM.md (section "Porting di tutta PicGIMX a XC8").
*/

#ifndef _PGIMX_USART_H_
	#define _PGIMX_USART_H_

	#include <xc.h>

	//---[ Configuration flags for OpenUSART() ]---
	#define USART_TX_INT_ON			0x80		//!< Transmit interrupt enabled
	#define USART_TX_INT_OFF		0x00		//!< Transmit interrupt disabled
	#define USART_RX_INT_ON			0x40		//!< Receive interrupt enabled
	#define USART_RX_INT_OFF		0x00		//!< Receive interrupt disabled
	#define USART_SYNCH_MODE		0x20		//!< Synchronous mode
	#define USART_ASYNCH_MODE		0x00		//!< Asynchronous mode
	#define USART_NINE_BIT			0x10		//!< 9-bit transmit / receive
	#define USART_EIGHT_BIT			0x00		//!< 8-bit transmit / receive
	#define USART_CONT_RX			0x08		//!< Continuous reception (CREN)
	#define USART_SINGLE_RX			0x00		//!< Single reception
	#define USART_BRGH_HIGH			0x04		//!< High baud rate (BRGH = 1)
	#define USART_BRGH_LOW			0x00		//!< Low baud rate (BRGH = 0)

	/*!	\fn		void OpenUSART( unsigned char config , unsigned int spbrg )
		\brief	Configures and enables the USART. spbrg is the 16 bit baud rate register (SPBRGH:SPBRG).
	*/
	static inline void OpenUSART( unsigned char config , unsigned int spbrg ) {
		SPBRG  = (unsigned char)( spbrg & 0xFF );
		SPBRGH = (unsigned char)( ( spbrg >> 8 ) & 0xFF );
		TXSTAbits.SYNC = ( config & USART_SYNCH_MODE ) ? 1 : 0;
		TXSTAbits.TX9  = ( config & USART_NINE_BIT ) ? 1 : 0;
		TXSTAbits.BRGH = ( config & USART_BRGH_HIGH ) ? 1 : 0;
		RCSTAbits.RX9  = ( config & USART_NINE_BIT ) ? 1 : 0;
		RCSTAbits.CREN = ( config & USART_CONT_RX ) ? 1 : 0;
		RCSTAbits.SREN = 0;
		PIE1bits.TXIE  = ( config & USART_TX_INT_ON ) ? 1 : 0;
		PIE1bits.RCIE  = ( config & USART_RX_INT_ON ) ? 1 : 0;
		RCSTAbits.SPEN = 1;		//serial port enabled (RX and TX pins)
		TXSTAbits.TXEN = 1;		//transmitter enabled
	}

	/*!	\fn		void CloseUSART( void )
		\brief	Disables the USART and its interrupts.
	*/
	static inline void CloseUSART( void ) {
		TXSTAbits.TXEN = 0;
		RCSTAbits.SPEN = 0;
		RCSTAbits.CREN = 0;
		PIE1bits.TXIE  = 0;
		PIE1bits.RCIE  = 0;
	}

	/*!	\fn		unsigned char DataRdyUSART( void )
		\brief	1 when a received byte is waiting in RCREG.
	*/
	static inline unsigned char DataRdyUSART( void ) {
		return PIR1bits.RCIF ? 1 : 0;
	}

	/*!	\fn		char ReadUSART( void )
		\brief	Reads the received byte. Check DataRdyUSART() first.
	*/
	static inline char ReadUSART( void ) {
		return (char)RCREG;
	}

	/*!	\fn		void WriteUSART( char data )
		\brief	Sends a byte. Wait with BusyUSART() before the next one.
	*/
	static inline void WriteUSART( char data ) {
		TXREG = (unsigned char)data;
	}

	/*!	\fn		unsigned char BusyUSART( void )
		\brief	1 while the last byte is still being shifted out.
	*/
	static inline unsigned char BusyUSART( void ) {
		return TXSTAbits.TRMT ? 0 : 1;
	}

#endif
