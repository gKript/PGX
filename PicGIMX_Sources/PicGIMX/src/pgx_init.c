/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_init.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx.h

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
		\file		pgx_init.c
		\version	0.5-0
		\date		2002 - 2015
		\brief		To properily initiate the PicGIMX library.
		\author		Danilo Zannoni (AsYntote)
		\author		Corrado Tumiati (SkyMatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#include "pgx.h"

#if PGX_PROJECT_STATE == PGX_DEBUG
	#warning	PicGIMX >>> Message >>> This file is always compiled.
#endif

void pgx_initialize( void ) {
	
	#if ( PGX_POWER_GOOD_DELAY > 0 )
		#warning	PicGIMX >>> Message >>> Power good delay set to PGX_POWER_GOOD_DELAY [ms].
		pgx_delay_msec( PGX_POWER_GOOD_DELAY );
	#endif
	
	#if ( PGIMX_BOARD == PGX_BOARD_A )
		pgx_board_a_init();
	#endif
	
	#if	( PGX_USE_INTERNAL_OSC == PGX_ENABLE )
		pgx_internal_osc_init( );
	#endif

	ADCON1 = 0x0f;

	#if	( PGIMX_TIMER == PGX_ENABLE )
		pgx_timer_init( );
	#endif

	#if	( PGIMX_EVENTS == PGX_ENABLE )
		pgx_event_init( );
	#endif

	#if ( PGIMX_CAL_DELAY == PGX_ENABLE )
		pgx_delay_NinstusCalc( );
	#endif

	#if ( PGIMX_I2C == PGX_ENABLE )
		pgx_i2c_init( );
	#endif
	
	#if	( PGIMX_PWM == PGX_ENABLE )
		pgx_pwm_init( );
	#endif

	#if	( PGIMX_AD_CONVERTER == PGX_ENABLE )
		pgx_adc_init( );
	#endif

	#if	( PGIMX_EE == PGX_ENABLE )
		pgx_ee_init( );
	#endif

	#if	( PGIMX_ENCODER == PGX_ENABLE )
		pgx_encoder_init( );
	#endif

	#if	( PGIMX_LCD_HD44780 == PGX_ENABLE )
		pgx_lcd_hd44780_init( );
	#endif

	#if	( PGIMX_LCD_PCD8544 == PGX_ENABLE )
		pgx_lcd_pcd8544_init( );
        #endif

//	#if	( PGIMX_LCD_9340 == PGX_ENABLE )
//		pgx_lcd_9340_init( );
//	#endif

	#if	( PGIMX_SERIAL == PGX_ENABLE )			//To init after lcd-pcd8544 and lcd-char
		pgx_serial_init();
	#endif
	
	#if	( PGIMX_EXTERNAL_MEMORY == PGX_ENABLE )
		pgx_delay( 10 , PGX_MSEC );				// Delay to wait memory becomes ready; no chip-select allowed
		pgx_external_memory_init( );
	#endif
	
	#if ( PGIMX_3WIRE == PGX_ENABLE )
		pgx_3wire_init( );
	#endif

	#if ( PGIMX_RTC_DS1302 == PGX_ENABLE )
		pgx_rtc_ds1302_init( );
	#endif
	
	#if ( PGIMX_AMG88XX == PGX_ENABLE )
		pgx_amg88xx_init( );
	#endif
	
	#if ( PGIMX_DDS_AD9851 == PGX_ENABLE )
		pgx_dds_ad9851_init( );
	#endif

	#if ( PGIMX_SSP == PGX_ENABLE )
		pgx_ssp_init( );
	#endif

	#if ( PGIMX_FLASH_LVP == PGX_ENABLE )
		pgx_flash_lvp_init( );
	#endif
}


