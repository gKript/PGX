/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_error.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_error.h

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
		\file		pgx_error.c
		\version	0.5-0
		\date		2002 - 2015
		\brief		To know which error we have done.
		\author		Danilo Zannoni (AsYntote)
		\author		Corrado Tumiati (SkyMatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/


#include "pgx.h"


#if ( PGIMX_ERROR == PGX_ENABLE )

	#warning	PicGIMX >>> Message >>> This file is compiling

	_pgx_Uint32_VAL	pgx_error_state;

	const char *	pgx_error_severity_str( _pgx_Uint8 severity ) {   //kmod added const
		switch( severity ) {
			case PGX_ERROR_WARNING : {
				return "Warning";
			}
			case PGX_ERROR_CRITICAL : {
				return "Critical";
			}
			case PGX_ERROR_ERROR : {
				return "Error";
			}
			case PGX_ERROR_FATAL : {
				return "Fatal";
			}
		}
        return "Undefined";     //kmod added
	}


	void		pgx_error_set( _pgx_Uint8 module , _pgx_Uint8 code , _pgx_Uint8 severity ) {
            PGX_ERROR_CODE       = code;
            PGX_ERROR_MODULE     = module;
            PGX_ERROR_SEVERITY   = severity;
            #if ( ( PGX_ERROR_LED_PRESENT == PGX_YES ) || ( ( PGIMX_LCD_HD44780 == PGX_ENABLE ) && ( PGX_ERROR_LCD_PRESENT == PGX_HD44780 ) ) )
                if ( PGX_ERROR_SEVERITY == PGX_ERROR_FATAL )
					pgx_error_led();
            #endif
        }


	char *	pgx_error_code_to_module( _pgx_Uint8 module ) {
		char res[16];
		switch( module ) {
			case PGX_ERROR_SPI : {
				strcpy( res , "SPI" );
				break;
			}
			case PGX_ERROR_I2C : {
				strcpy( res , "I2C" );
				break;
			}
			case PGX_ERROR_ADC : {
				strcpy( res , "ADC" );
				break;
			}
			case PGX_ERROR_TIMER : {
				strcpy( res , "TIMER" );
				break;
			}
			case PGX_ERROR_PWM : {
				strcpy( res , "PWM" );
				break;
			}
			case PGX_ERROR_FTOA : {
				strcpy( res , "FTOA" );
				break;
			}
			case PGX_ERROR_SENSOR : {
				strcpy( res , "SENSOR" );
				break;
			}
			case PGX_ERROR_RTC_DS1302 : {
				strcpy( res , "RTC_DS1302" );
				break;
			}
		}
		return res;
	}

	#if ( PGX_ERROR_LED_PRESENT == PGX_YES )

		void	pgx_error_led_sequence ( void ) {
			PGX_ERROR_LED = PGX_OFF;
			pgx_delay_sec( 1 );
			PGX_ERROR_LED = PGX_ON;
			pgx_delay_msec( 50 );
			PGX_ERROR_LED = PGX_OFF;
			pgx_delay_msec( 100 );
			PGX_ERROR_LED = PGX_ON;
			pgx_delay_msec( 50 );
			PGX_ERROR_LED = PGX_OFF;
			pgx_delay_msec( 100 );
			PGX_ERROR_LED = PGX_ON;
			pgx_delay_msec( 50 );
			PGX_ERROR_LED = PGX_OFF;
			pgx_delay_msec( 100 );
			PGX_ERROR_LED = PGX_ON;
			pgx_delay_msec( 50 );
			PGX_ERROR_LED = PGX_OFF;
			pgx_delay_msec( 100 );
			PGX_ERROR_LED = PGX_ON;
			pgx_delay_msec( 200 );
			PGX_ERROR_LED = PGX_OFF;
			pgx_delay_msec( 200 );
		}


		void	pgx_error_led ( void ) {
			_pgx_Uint8 GIE_state , PIE_state , TRIS_state;
			TRIS_state = PGX_ERROR_LED_TRIS;
			PGX_ERROR_LED_TRIS = PGX_OUT;
			#if	( PGIMX_EVENTS == PGX_ENABLE )
				GIE_state = PGX_INTERRUPT_GLOBAL_ENABLE;
				PIE_state = PGX_INTERRUPT_PERIPHERAL_ENABLE;
				pgx_event_set( PGX_EVENT_ANY , PGX_DISABLE );
			#endif
			switch ( PGX_ERROR_SEVERITY ) {
				case PGX_ERROR_CRITICAL : {
					pgx_error_led_sequence();
					break;
				}
				case PGX_ERROR_ERROR : {
					pgx_error_led_sequence();
					pgx_error_led_sequence();
					pgx_error_led_sequence();
					break;
				}
				case PGX_ERROR_FATAL : {
					#if ( ( PGIMX_LCD_HD44780 == PGX_ENABLE ) && ( PGX_ERROR_LCD_PRESENT == PGX_HD44780 ) )	/* HD44780 LCD */
						pgx_lcd_hd44780_clear( PGX_CONTROLLER_0 );
						pgx_lcd_hd44780_write( PGX_CONTROLLER_0 , 0 , 0 , "Error on %s" , pgx_error_code_to_module( PGX_ERROR_MODULE ) );
						pgx_lcd_hd44780_write( PGX_CONTROLLER_0 , 1 , 0 , "Code : %d" , (unsigned int)PGX_ERROR_CODE );
					#endif
					PGX_INFINITE_LOOP {
						pgx_error_led_sequence();
					}
					break;
				}
			}
			PGX_ERROR_LED_TRIS = TRIS_state;
			#if ( PGIMX_EVENTS == PGX_ENABLE )
				if ( GIE_state )
					pgx_event_set( PGX_EVENT_GLOBAL , PGX_ENABLE );
				if ( PIE_state )
					pgx_event_set( PGX_EVENT_PERIPHERAL , PGX_ENABLE );
			#endif
		}
	#endif
#endif


