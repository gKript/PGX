/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_serial.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_serial.h

	START LICENSE	GPL	V3.0

		PicGIMX is a "modular library from scratch".
		PicGIMX is developed to work with PIC18F (R) MCU family only.

		Copyright (C) 2015  gKript.org - We.PIC project - <http://www.gkript.org>

		This program is free software: you can redistribute it and/or modify
		it under the terms of the GNU General Public License as published by
		the Free Software Foundation, either version 3 of the License, or
		(at your option) any later version.

		This program is distributed in the hope that it will be useful,
		but WITHOUT ANY WARRANTY; without even the implied warranty of
		MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
		GNU General Public License for more details.

		You should have received a copy of the GNU General Public License
		along with this program.  If not, see <http://www.gnu.org/licenses/>.

	END LICENSE
 */

 /*!
		\file		pgx_serial.c
		\version	0.5-0
		\date		2002 - 2015
		\brief		Calculates the parameters needed to obtain the baud rate defined by the user, or automatically searches for the highest.
		\author		Danilo Zannoni (AsYntote)
		\author		Corrado Tumiati (SkyMatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/



#include "pgx.h"

#if ( PGIMX_SERIAL == PGX_ENABLE )

	#if	( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif
	
	_pgx_Uint8	pgx_serial_bitconf_cycle_index;			//cycle index 
	_pgx_Uint8	pgx_serial_baudrate_cycle_index;			//baudrate index
	_pgx_Uint8	pgx_serial_baudrate_debug_index;			//baudrate debug index
	
	_pgx_Uint32	pgx_serial_baudrate_value_wanted;		//9600
	_pgx_Uint32	pgx_serial_baudrate_value_calculated;	//9615
	_pgx_float	pgx_serial_baudrate_error;				//0.16 [%]
	_pgx_Uint16	pgx_serial_baudrate_reg;					//[SPBRGH:SPBRG]
	_pgx_Uint16	pgx_serial_baudrate_reg_size;			//8bit => 0xFF; 16 bit => 0xFFFF;
	_pgx_float	pgx_serial_baudrate_reg_calculated;		//
	_pgx_Uint8	pgx_serial_baudrate_divisor;				// 4, 16 o 64; vedi tabella pag.205 4620
	_pgx_Uint8 	pgx_serial_baudrate_index;				//from ( 0 -> 115200 ) to ( 7 -> 300 );
	_pgx_Uint8 	pgx_serial_baudrate_speed;				//for OpenUSART: 64 for BRGH = 0; 16 for BRGH = 0;
	
	_pgx_Uint8 pgx_serial_string_baudrate[16];
	_pgx_Uint8 pgx_serial_string_error[100];				//to re-define
	
	//extern	rom const _pgx_Uint8 font_5x8[];
	
	//---[ Serial Init ]---
	_pgx_int8 pgx_serial_init( void ) {
		//--------------------------------------------------
		//	Configure tris USART.
		//	Set in INPUT TX and RX: the EUSART control will automatically reconfigure the pin from input to output as needed.
			PGX_SERIAL_TX_TRIS = 1;
			PGX_SERIAL_RX_TRIS = 1;
		
		//--------------------------------------------------
		//	MANUAL MODE
		#if ( PGIMX_SERIAL_BAUDRATE_MODE == PGX_MANUAL )
			pgx_serial_baudrate_speed = PGIMX_SERIAL_BAUDRATE_SPEED;
			pgx_serial_baudrate_reg = PGIMX_SERIAL_BAUDRATE_REGISTER;
			
		//--------------------------------------------------
		//	SEMI-AUTOMATIC and AUTOMATIC MODE
		#else
			//--------------------------------------------------
			// Configure debug tris PIN	
			#if ( PGIMX_SERIAL_DEBUG_TO_PIN == PGX_ENABLE )
				PGIMX_SERIAL_DEBUG_PIN_TRIS = PGX_OUT;
				PGIMX_SERIAL_DEBUG_PIN = 0;
				pgx_delay( 1 , PGX_SEC );
			#endif
			
			//--------------------------------------------------
			// Configure debug tris pin Buzzer
			#if ( PGIMX_SERIAL_DEBUG_TO_BUZZER == PGX_ENABLE )
				PGX_BUZZER_PIN_TRIS = PGX_OUT;
				PGX_BUZZER_PIN = 0;
			#endif
			
			//--------------------------------------------------
			TXSTAbits.SYNC = 0;									//Only asynchronous mode used
			
			//--------------------------------------------------
			//	Looking for the configuration with percentage error (%) lower then user's specification
			for ( pgx_serial_baudrate_cycle_index = 0; pgx_serial_baudrate_cycle_index < PGX_SERIAL_BAUDRATE_VALUE_QUANTITY; pgx_serial_baudrate_cycle_index++ ) {
			
				for ( pgx_serial_bitconf_cycle_index = 0; pgx_serial_bitconf_cycle_index < 4; pgx_serial_bitconf_cycle_index++ ) {
					switch ( pgx_serial_bitconf_cycle_index ) {
						case 0: {
							BAUDCONbits.BRG16 = 0;				//8bit; /64; Fosc/[64(reg+1)];
							TXSTAbits.BRGH = 0;
							pgx_serial_baudrate_reg_size = 0xFF;
							pgx_serial_baudrate_divisor = 64;
							break;
						}
						case 1: {
							BAUDCONbits.BRG16 = 0;				//8bit; /16; Fosc/[16(reg+1)];
							TXSTAbits.BRGH = 1;
							pgx_serial_baudrate_reg_size = 0xFF;
							pgx_serial_baudrate_divisor = 16;
							break;
						}
						case 2: {
							BAUDCONbits.BRG16 = 1;				//16bit; /16; Fosc/[16(reg+1)];
							TXSTAbits.BRGH = 0;
							pgx_serial_baudrate_reg_size = 0xFFFF;
							pgx_serial_baudrate_divisor = 16;
							break;
						}
						case 3: {
							BAUDCONbits.BRG16 = 1;				//16bit; /4; Fosc/[4(reg+1)];
							TXSTAbits.BRGH = 1;
							pgx_serial_baudrate_reg_size = 0xFFFF;
							pgx_serial_baudrate_divisor = 4;
							break;
						}
					}
					
					#if ( PGIMX_SERIAL_BAUDRATE_MODE == PGX_SEMI_AUTOMATIC )
						pgx_serial_baudrate_value_wanted = PGIMX_SERIAL_BAUDRATE;
					#endif
					
					#if ( PGIMX_SERIAL_BAUDRATE_MODE == PGX_AUTOMATIC )
						pgx_serial_baudrate_value_wanted = pgx_serial_baudrate_converter( pgx_serial_baudrate_cycle_index );
					#endif
					
					pgx_serial_baudrate_reg_calculated = ( ( ( ( PGX_CLOCK * 1000000 ) / (_pgx_float)pgx_serial_baudrate_value_wanted ) / pgx_serial_baudrate_divisor ) - 1 );
					
					//	Make sure it is contained in the register
					if ( ( pgx_serial_baudrate_reg_calculated > 1 ) && ( pgx_serial_baudrate_reg_calculated <= pgx_serial_baudrate_reg_size ) ) {
					
						//pgx_serial_baudrate_value_calculated = (_pgx_Uint32)( ( PGX_CLOCK  * 1000000 ) / ( pgx_serial_baudrate_divisor * ( pgx_serial_baudrate_reg + 1 ) ) );
						pgx_serial_baudrate_value_calculated = (_pgx_Uint32)( ( PGX_CLOCK  * 1000000 ) / ( pgx_serial_baudrate_divisor * ( (_pgx_Uint32)( pgx_serial_baudrate_reg_calculated ) + 1 )  ) );
						pgx_serial_baudrate_error = ( ( ( (_pgx_float)pgx_serial_baudrate_value_calculated - (_pgx_float)pgx_serial_baudrate_value_wanted ) / (_pgx_float)pgx_serial_baudrate_value_wanted ) * 100 );
						
						if ( pgx_serial_baudrate_error < PGIMX_SERIAL_BAUDRATE_ACCURACY ) {
							pgx_serial_baudrate_reg = (_pgx_Uint16)pgx_serial_baudrate_reg_calculated;		//<=== TARGET
							
							pgx_serial_debug_ok();
							return PGX_OK;
						}
					}
				}
				
				pgx_serial_bitconf_cycle_index = 0;
				
				#if ( PGIMX_SERIAL_BAUDRATE_MODE == PGX_SEMI_AUTOMATIC )	//se e' manuale il for 0-7 deve fare un giro solo perche' il br e' prefissato dall'utente
					pgx_serial_debug_fail();
					return PGX_SERIAL_ERROR_BAUDRATE_NOT_FOUND;
					//break;										//pgx_serial_baudrate_cycle_index = 7; il breack mantiene l'informazione d'uscita perche' non modifica il valore del contatore
				#endif	
			}
			#if ( PGIMX_SERIAL_BAUDRATE_MODE == PGX_AUTOMATIC )
				pgx_serial_debug_fail();
				return PGX_SERIAL_ERROR_BAUDRATE_NOT_FOUND;
			#endif
		#endif
        return ( 1 );       //kmod da valutare se applicare a tutti!!!
	}
	//---[ END Init ]---

	
	//---[ Debug Ok ]---
	void pgx_serial_debug_ok( void ) {
		//--------------------------------------------------
		//	Debug output to PIN
		#if ( PGIMX_SERIAL_DEBUG_TO_PIN == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL )
			
			//------------------------------------------------
			//	Debug output to PIN ( Automatic mode )	( OK )
			#if ( PGIMX_SERIAL_BAUDRATE_MODE == PGX_AUTOMATIC )

				for ( pgx_serial_baudrate_debug_index = 0; pgx_serial_baudrate_debug_index < ( pgx_serial_baudrate_cycle_index + 1 ); pgx_serial_baudrate_debug_index++ ) {
					PGIMX_SERIAL_DEBUG_PIN = 1;			// OK - AUTOMATIC: The number of flashes indicates the baud rate found ( see table ).
					pgx_delay( 500 , PGX_MSEC );
					PGIMX_SERIAL_DEBUG_PIN = 0;
					pgx_delay( 500 , PGX_MSEC );
				}
				pgx_delay( 1 , PGX_SEC );
			#endif
			
			//----------------------------------------------------
			//	Debug output to PIN ( Semi-Automatic mode )	( OK )
			#if ( PGIMX_SERIAL_BAUDRATE_MODE == PGX_SEMI_AUTOMATIC )

				PGIMX_SERIAL_DEBUG_PIN = 1;			// OK - MANUAL: A long flash.
				pgx_delay( 3 , PGX_SEC );
				PGIMX_SERIAL_DEBUG_PIN = 0;
				pgx_delay( 1 , PGX_SEC );
			#endif
		#endif
		
		//------------------------------------------------
		//	Debug output to BUZZER					( OK )
		#if ( PGIMX_SERIAL_DEBUG_TO_BUZZER == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL )
			pgx_beep( PGX_BEEP_HIGH , PGX_BEEP_SHORT );		// OK - AUTOMATIC and MANUAL: A long beep.
		#endif
		
		//------------------------------------------------
		//	Debug output to LCD-PCD8544				( OK )
		#if ( PGIMX_SERIAL_DEBUG_TO_LCD_PCD8544 == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL )
			pgx_lcd_pcd8544_init( );															//SE NON LA RIFACCIO QUA VENGONO AREE NERE
			pgx_lcd_pcd8544_font_select( font_5x8 );
			pgx_lcd_pcd8544_backlight( PGX_ON );
			pgx_lcd_pcd8544_set_pos( 0 , 0 );
			pgx_lcd_pcd8544_send_string_rom( ">   PicGIMX   <" );
			pgx_lcd_pcd8544_set_pos( 0 , 2 );
			pgx_lcd_pcd8544_send_string_rom( "USART AutoConf" );
			pgx_lcd_pcd8544_set_pos( 0 , 3 );
			pgx_lcd_pcd8544_send_string_rom( "Baud :" );
			pgx_lcd_pcd8544_set_pos( 40 , 3 );
			pgx_lcd_pcd8544_send_string( ltoa( pgx_serial_baudrate_value_wanted, pgx_serial_string_baudrate ) );
			pgx_lcd_pcd8544_set_pos( 0 , 4 );
			pgx_lcd_pcd8544_send_string_rom( "Err% :" );
			pgx_lcd_pcd8544_set_pos( 40 , 4 );
			sprintf( pgx_serial_string_error, "%2.3f", pgx_serial_baudrate_error );							//NON STAMPA
			//sprintf( pgx_serial_string_error, "%2.3f", pgx_serial_baudrate_error );
			pgx_lcd_pcd8544_send_string( pgx_serial_string_error );
			//pgx_lcd_pcd8544_send_string( ltoa( pgx_serial_baudrate_error, pgx_serial_string_error ) );
			//pgx_delay( PGIMX_SERIAL_DEBUG_LCD_DELAY , PGX_SEC );
			//pgx_beep( PGX_BEEP_LOW , PGX_BEEP_SHORT );
		#endif
		
		//--------------------------------------------------
		//	Debug output to LCD-HD44780				( OK )
		#if ( PGIMX_SERIAL_DEBUG_TO_LCD_HD44780 == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL )
			pgx_lcd_hd44780_write_p_int( 0 , 0 , 0 , "Baudrate: %d" , pgx_serial_baudrate_value_wanted );
		#endif
	}
	//---[ END Debug Ok]---
	
	
	//---[ Debug Fail]---
	void pgx_serial_debug_fail( void ) {
		//--------------------------------------------------
		//	Debug output to PIN						( Fail )
		#if ( PGIMX_SERIAL_DEBUG_TO_PIN == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL )
			PGIMX_SERIAL_DEBUG_PIN = 0;
			pgx_delay( 1 , PGX_SEC );
			for ( pgx_serial_baudrate_debug_index = 0; pgx_serial_baudrate_debug_index < 24; pgx_serial_baudrate_debug_index++ ) {
				PGIMX_SERIAL_DEBUG_PIN = 1;					//FAIL - AUTOMATIC and MANUAL: Many rapid flashes.
				pgx_delay( 200 , PGX_MSEC );
				PGIMX_SERIAL_DEBUG_PIN = 0;
				pgx_delay( 200 , PGX_MSEC );
			}
		#endif
		
		//--------------------------------------------------
		//	Debug output to BUZZER					( Fail )
		#if ( PGIMX_SERIAL_DEBUG_TO_BUZZER == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL )
			pgx_beep( PGX_BEEP_LOW , PGX_BEEP_LONG );			//FAIL - AUTOMATIC and MANUAL: Three short beep.
			pgx_delay( 250 , PGX_MSEC );
			pgx_beep( PGX_BEEP_LOW , PGX_BEEP_LONG );
			pgx_delay( 250 , PGX_MSEC );
			pgx_beep( PGX_BEEP_LOW , PGX_BEEP_LONG );				
			//    pgx_beep( PGX_BEEP_LOW , PGX_BEEP_SHORT );
			//    pgx_beep( PGX_BEEP_MID , PGX_BEEP_SHORT );
			//    pgx_beep( PGX_BEEP_HIGH , PGX_BEEP_LONG );
		#endif
	}
	//---[ END Debug Fail]---

	
	//---[ Open ]---
	void pgx_serial_open( void ) {
	//--------------------------------------------------
		#if ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL )
			if ( TXSTAbits.BRGH == 0 )
				pgx_serial_baudrate_speed = USART_BRGH_LOW;		//64
			else
				pgx_serial_baudrate_speed = USART_BRGH_HIGH;		//16
		#endif
		
		OpenUSART ( USART_ASYNCH_MODE			|
					USART_EIGHT_BIT				|
					PGIMX_SERIAL_RX_MODE			|
					pgx_serial_baudrate_speed,
					pgx_serial_baudrate_reg );		//spbrg e' un "unsigned int", quindi scriviamo direttamente il reg che e' _pgx_Uint16
		/*
		void OpenUSART( unsigned char config, unsigned int spbrg);
		USART Mode: 		USART_ASYNCH_MODE  	Asynchronous Mode
		Transmission Width:	USART_EIGHT_BIT      8-bit transmit/receive
		Reception mode:     USART_SINGLE_RX      Single reception
							USART_CONT_RX        Continuous reception
		Baud rate:          USART_BRGH_HIGH      High baud rate
							USART_BRGH_LOW       Low baud rate

		spbrg		Asynchronous mode, high speed:	Fosc / (16 * (spbrg + 1))
					Asynchronous mode, low speed:	Fosc / (64 * (spbrg + 1))
					Synchronous mode:				Fosc / (4 * (spbrg + 1))

		OpenUSART ( USART_ASYNCH_MODE |
					USART_EIGHT_BIT   |
					USART_CONT_RX     |
					USART_BRGH_HIGH,
					25                );
		*/
	}
	//---[ END Open ]---
	
	
	//---[ Close ]---
	void pgx_serial_close( void ) {
	//--------------------------------------------------
		CloseUSART();
	}
	//---[ END Close ]---
	
	
	//---[ Baud-Rate Converter ]---
	_pgx_Uint32	pgx_serial_baudrate_converter( _pgx_Uint8 pgx_serial_baudrate_index ) {
	//--------------------------------------------------
		/*-----------------------		
		Baud-Rate	Index	Size
		-------------------------		Note: For debug pin, pulse in out are "Index + 1"
		115200		  0		3byte
		57600		  1		  "
		38400		  2		  "	
		19200		  3		  "
		9600		  4		  "
		4800		  5		  "
		2400		  6		  "
		1200	 	  7	 	  "
		300			  8		2byte
		-----------------------*/
		switch ( pgx_serial_baudrate_index ) {
			case 0:
			{
				return( PGX_SERIAL_BAUDRATE_115200 );
			}
			case 1:
			{
				return( PGX_SERIAL_BAUDRATE_57600 );
			}
			case 2:
			{
				return( PGX_SERIAL_BAUDRATE_38400 );
			}
			case 3:
			{
				return( PGX_SERIAL_BAUDRATE_19200 );
			}
			case 4:
			{
				return( PGX_SERIAL_BAUDRATE_9600 );
			}
			case 5:
			{
				return( PGX_SERIAL_BAUDRATE_4800 );
			}
			case 6:
			{
				return( PGX_SERIAL_BAUDRATE_2400 );
			}
			case 7:
			{
				return( PGX_SERIAL_BAUDRATE_1200 );
			}
			case 8:
			{
				return( PGX_SERIAL_BAUDRATE_300 );
			}
			default: {
			return( 0 );		//index out of range: no baud rate. Before the XC8 port this path had no return (undefined value)
			//	break;
			}
		}
	}
	//---[ END Baud-Rate Converter ]---	

	//---[ Single byte, blocking ]---
	/*!	Sends one byte; waits until the transmitter is free. Written on pgx_usart.h (as in the PGX 2021 version, same names). */
	void pgx_serial_write_byte( _pgx_Uint8 pgx_data ) {
		while( BusyUSART() );
		WriteUSART( (char)pgx_data );
	}

	/*!	Waits for a byte and returns it. No timeout: use DataRdyUSART() first if the caller can not wait forever. */
	_pgx_Uint8 pgx_serial_read_byte( void ) {
		while( ! DataRdyUSART() );
		return( (_pgx_Uint8)ReadUSART() );
	}

#endif

		//--------------------------------------------------
		//PGX_SERIAL_BAUDRATE_SPEED_LOW  64	---> Set BRGH = 0
		//PGX_SERIAL_BAUDRATE_SPEED_HIGH 16	---> Set BRGH = 1
		//pgx_serial_baudrate_calc = ( PGX_CLOCK / ( pgx_serial_baudrate_divisor * ( pgx_serial_baudrate_reg + 1 ) ) );
		//pgx_serial_baudrate_max_high_speed = ( PGX_CLOCK / ( PGX_SERIAL_BAUDRATE_SPEED_HIGH ) ); 	//pgx_serial_baudrate_reg = [SPBRGH:SPBRG] = 0
		//pgx_serial_baudrate_max_low_speed = ( PGX_CLOCK / ( PGX_SERIAL_BAUDRATE_SPEED_LOW ) ); 	//pgx_serial_baudrate_reg = [SPBRGH:SPBRG] = 0
		//--------------------------------------------------
		//PGX_SERIAL_BAUDRATE_SPEED_LOW  64	---> Set BRGH = 0
		//PGX_SERIAL_BAUDRATE_SPEED_HIGH 16	---> Set BRGH = 1
		//pgx_serial_baudrate_calc = ( PGX_CLOCK / ( pgx_serial_baudrate_divisor * ( pgx_serial_baudrate_reg + 1 ) ) );
		//pgx_serial_baudrate_min_high_speed = ( PGX_CLOCK / PGX_SERIAL_BAUDRATE_SPEED_HIGH / 65536 ); //pgx_serial_baudrate_reg = [SPBRGH:SPBRG] = 65535 ( +1 = 65536 )
		//pgx_serial_baudrate_min_low_speed = ( PGX_CLOCK / PGX_SERIAL_BAUDRATE_SPEED_LOW / 65536 ); //pgx_serial_baudrate_reg = [SPBRGH:SPBRG] = 65535 ( +1 = 65536 )
		//--------------------------------------------------
		//Those are for 24F, but can help
		//MAX baud rate (BRGH=0) possible is FCY/64 (for [SPBRGH:SPBRG]=0)
		//MIN baud rate (BRGH=0) possible is FCY/(64 * 65536)
		//--------------------------------------------------
		//MAX baud rate (BRGH=1) possible is FCY/16 (for [SPBRGH:SPBRG]=0)
		//MIN baud rate (BRGH=1) possible is FCY/(16 * 65536)		
		//--------------------------------------------------

	
/*		//Asynchronous mode
		//--------------------------------------------------
		BRG16:
			1 = 16-bit Baud Rate Generator : SPBRGH and SPBRG			pgx_serial_baudrate_reg -> _pgx_Uint16
			0 = 8-bit  Baud Rate Generator : SPBRG only					pgx_serial_baudrate_reg -> _pgx_Uint8
		//--------------------------------------------------
		BRGH:
			1 = High speed		Fosc / ( 16 * (spbrg + 1 ) )			pgx_serial_baudrate_divisor = 16;
			0 = Low speed		Fosc / ( 64 * (spbrg + 1 ) )			pgx_serial_baudrate_divisor = 64;
		//--------------------------------------------------
		Desired Baud Rate = FOSC / ( 64 * ( [SPBRGH:SPBRG] + 1 ) )
		
		SPBRGH:SPBRG = ( ( FOSC / Desired Baud Rate ) / 64 ) - 1
					 = ( ( 16000000 / 9600 ) / 64 ) - 1
					 = [ 25.042 ] = 25
					 
		Calculated Baud Rate = 16000000 / ( 64 ( 25 + 1 ) ) = 9615
	 
		Error	= ( Calculated Baud Rate - Desired Baud Rate ) / Desired Baud Rate
				= ( 9615 - 9600 ) / 9600 = 0.16%
		//--------------------------------------------------
		//Look for max baudrate with lower % error
		//There are 4 cases
		BRGH = 0; BRG16 = 0;
		BRGH = 0; BRG16 = 1;
		BRGH = 1; BRG16 = 0;
		BRGH = 1; BRG16 = 1;
*/	


	//---[ Baud-Rate Reg Calculator ]---
/*	_pgx_float pgx_serial_baudrate_reg_calculator( _pgx_Uint32 pgx_serial_baudrate_value_wanted, _pgx_Uint8 pgx_serial_baudrate_divisor ) {
		//--------------------------------------------------
		//pgx_serial_baudrate_reg = ( ( ( PGX_CLOCK / pgx_serial_baudrate_wanted ) / pgx_serial_baudrate_divisor ) - 1 );
		return ( ( ( PGX_CLOCK / pgx_serial_baudrate_value_wanted ) / pgx_serial_baudrate_divisor ) - 1 );
	}
	//---[ END Baud-Rate Calculator ]---
*/	
	
	//---[ Baud-Rate Value Calculator ]---
/*	_pgx_Uint32 pgx_serial_baudrate_value_calculator( _pgx_Uint32 pgx_serial_baudrate_reg, _pgx_Uint8 pgx_serial_baudrate_divisor ) {
		//--------------------------------------------------
		//pgx_serial_baudrate_calc = ( PGX_CLOCK / ( pgx_serial_baudrate_divisor * ( pgx_serial_baudrate_reg + 1 ) ) );
		return (_pgx_Uint32)( PGX_CLOCK / ( pgx_serial_baudrate_divisor * ( pgx_serial_baudrate_reg + 1 ) ) );
	}
	//---[ END Baud-Rate Value Calculator ]---
*/

	//---[ Baud-Rate Error Calculator ]---
/*	_pgx_float pgx_serial_baudrate_error_calculator( _pgx_Uint32 pgx_serial_baudrate_value_calculated, _pgx_Uint32 pgx_serial_baudrate_value_wanted ) {
		//--------------------------------------------------
		//
		return ( ( (_pgx_float)pgx_serial_baudrate_value_calculated - (_pgx_float)pgx_serial_baudrate_value_wanted ) / (_pgx_float)pgx_serial_baudrate_value_wanted );
	}
	//---[ END Baud-Rate Error Calculator ]---
*/

	