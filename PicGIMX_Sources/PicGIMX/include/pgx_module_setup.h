/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_module_setup.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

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
		\file		pgx_module_setup.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		Management modules: inclusions, dependencies and conflicts
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing.
  		\todo		<b>In the next Milestone</b> \n \n
					&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; \b #20 &ensp; - &ensp; Reduction and optimization of the use of Ram and Program. \n
					&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; \b #21 &ensp; - &ensp; Integrated watchdog manager. \n
					&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; \b #27 &ensp; - &ensp; Sermon - Programmable Serial Monitor. \n
					&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; \b #24 &ensp; - &ensp; AN914 - Dynamic Memory Allocation. \n
					&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; \b #19 &ensp; - &ensp; Reset manager. \n
					&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; \b #31 &ensp; - &ensp; XC8 integration. \n
					&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; \b #22 &ensp; - &ensp; SMBus implementation. \n
					&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; \b #26 &ensp; - &ensp; Simple encryption algorithm. \n

		\todo		Wire the new modules pgx_ctrl, pgx_ai_input and pgx_ai_net into the module system (pgx_module_setup_public.h, pgx_module_setup.h, pgx.h), and check every module both enabled and disabled: a disabled module must produce no code and no data.
*/
#ifndef _PGIMX_MODULE_SETUP_H_
	#define	_PGIMX_MODULE_SETUP_H_

	//------------------------------------------------------------------------------
	//      F O R   D E B U G   O N L Y
	//------------------------------------------------------------------------------

	#define PGIMX_ALL_MODULES_DISABLED   PGX_DISABLE				// PGX_ENABLE   PGX_DISABLE
	
	//------------------------------------------------------------------------------
	//      I N C L U S I O N   O F   P U B L I C   F I L E S
	//------------------------------------------------------------------------------

	#include "pgx_project_setup_public.h"

	#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE ) && ( PGX_PROJECT_INFO_SHOW == PGX_ENABLE )
		#warning	-
		#warning	-
		#warning	PicGIMX >>> Project: [ PGX_PROJECT_NAME  V PGX_PROJECT_VERSION_MAJOR . PGX_PROJECT_VERSION_MINOR ] by [ PGX_PROJECT_ORGANIZATION ]  -  Author: [ PGX_PROJECT_AUTHOR ]
		#warning	-
		#warning	-
	#endif

	#include "pgx_ezfuse.h"
	#define PGIMX_BOARD			PGX_BOARD_USER_DEFINED		// Only for Milestone 0.5
	#include "pgx_module_setup_public.h"

    #include "pgx_font_setup_public.h"
	#include "pgx_event_setup_public.h"
	#include "pgx_timer_setup_public.h"
	#include "pgx_pwm_setup_public.h"
	#include "pgx_serial_setup_public.h"
	#include "pgx_external_memory_setup_public.h"
	#include "pgx_amg88xx_setup_public.h"
	#include "pgx_sensor_setup_public.h"
	#if defined( PGIMX_SENSOR_ADC_REF_VOLT )
		#error	PicGIMX >>> SENSOR module >>> PGIMX_SENSOR_ADC_REF_VOLT is computed now: in pgx_sensor_setup_public.h set PGIMX_SENSOR_ADC_REF_MV in [mV] (2.49 V = 2490)
	#endif
	#if defined( PGIMX_SENSOR_ADC_REF_MV )
		#define	PGIMX_SENSOR_ADC_REF_VOLT		( (_pgx_float)PGIMX_SENSOR_ADC_REF_MV / 1000.0 )		//!< [V], for the code. Set PGIMX_SENSOR_ADC_REF_MV.
	#endif
	#include "pgx_gcp_setup_public.h"
	#include "pgx_ssp_setup_public.h"
	#include "pgx_prs_setup_public.h"
	//#include "pgx_dds_ad9851_setup_public.h"
	//
    #include "pgx_hardware_setup.h"

	//------------------------------------------------------------------------------	
	//		D E P E N D E N C Y    M A N A G E M E N T
	//------------------------------------------------------------------------------	

	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   D E B U G
	//------------------------------------------------------------------------------
	#if ( PGIMX_ERROR == PGX_ENABLE )
		#if ( PGX_PROJECT_STATE != PGX_DEBUG )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must set the PROJECT STATE to DEBUG in pgx_project_setup_public.h as required by other modules or DISABLE the module that need DEBUG STATE
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
	#endif
	
	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   D E L A Y
	//------------------------------------------------------------------------------
	#if ( PGIMX_LCD_HD44780 == PGX_ENABLE ) || \
		( PGIMX_LCD_PCD8544 == PGX_ENABLE ) || \
		( PGIMX_LCD_9340 == PGX_ENABLE ) || \
		( PGIMX_BUZZER == PGX_ENABLE ) || \
		( ( PGIMX_SERIAL == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL ) && ( ( PGIMX_SERIAL_DEBUG_TO_PIN == PGX_ENABLE ) || ( PGIMX_SERIAL_DEBUG_TO_LCD_PCD8544 == PGX_ENABLE ) || ( PGIMX_SERIAL_DEBUG_TO_LCD_HD44780 == PGX_ENABLE ) ) ) || \
		( PGIMX_EXTERNAL_MEMORY == PGX_ENABLE ) || \
		( ( PGIMX_ERROR == PGX_ENABLE ) && ( PGX_ERROR_LED_PRESENT == PGX_YES ) ) || \
		( PGIMX_TIMER == PGX_ENABLE ) || \
		( PGIMX_ENCODER == PGX_ENABLE ) || \
		( PGIMX_DDS_AD9851 == PGX_ENABLE )
	
		#if ( PGIMX_CAL_DELAY == PGX_DISABLE )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must enable the DELAY module required by other modules
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
	#endif

	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   A D   C O N V E R T E R
	//------------------------------------------------------------------------------
	#if ( PGIMX_SENSOR == PGX_ENABLE )

		#if ( PGIMX_AD_CONVERTER == PGX_DISABLE )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must enable the AD CONVERTER module required by other modules
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
	#endif

	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   S P I
	//------------------------------------------------------------------------------
	#if ( ( PGIMX_LCD_PCD8544 == PGX_ENABLE ) || ( PGIMX_SERIAL_DEBUG_TO_LCD_PCD8544 == PGX_ENABLE ) || ( PGIMX_EXTERNAL_MEMORY == PGX_ENABLE ) )
		#if	( PGIMX_SPI == PGX_DISABLE )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must enable the SPI module required by other modules
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
	#endif

	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   I 2 C
	//------------------------------------------------------------------------------
	#if ( PGIMX_AMG88XX == PGX_ENABLE )
		#if	( PGIMX_I2C == PGX_DISABLE )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must enable the I2C module required by other modules
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
	#endif

	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   L C D - P C D 8 5 4 4
	//------------------------------------------------------------------------------
	#if ( ( PGIMX_SERIAL == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL ) && ( PGIMX_SERIAL_DEBUG_TO_LCD_PCD8544 == PGX_ENABLE ) )

		#if ( PGIMX_LCD_PCD8544 == PGX_DISABLE ) && defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must enable the LCD-PCD8544 module required by other modules
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
	#endif
	
	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   L C D - H D 4 4 7 8 0
	//------------------------------------------------------------------------------
	#if ( ( PGIMX_SERIAL == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL ) && ( PGIMX_SERIAL_DEBUG_TO_LCD_HD44780 == PGX_ENABLE ) ) \
		&& defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
		
		#if ( PGIMX_LCD_HD44780 == PGX_DISABLE )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must enable the LCD-HD44780 module required by other modules
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
	#endif

	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   B U Z Z E R
	//------------------------------------------------------------------------------
	#if ( ( PGIMX_SERIAL == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL ) && ( PGIMX_SERIAL_DEBUG_TO_BUZZER == PGX_ENABLE ) )
		 
		#if ( PGIMX_BUZZER == PGX_DISABLE )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must enable the BUZZER module required by other modules
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
	#endif
	
	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   3 W I R E
	//------------------------------------------------------------------------------
	#if ( PGIMX_RTC_DS1302 == PGX_ENABLE )
		 
		#if ( PGIMX_3WIRE == PGX_DISABLE )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must enable the 3WIRE module required by other modules
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
	#endif
	
	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   R T C - D S 1 3 0 2
	//------------------------------------------------------------------------------
	#if ( PGIMX_RTC_DS1302 == PGX_ENABLE )
		 
		#if ( PGIMX_3WIRE == PGX_DISABLE )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must enable the 3WIRE module required by other modules
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
	#endif
	
	//------------------------------------------------------------------------------
	//	D e p e n d e n c y   o n   F O N T S
	//------------------------------------------------------------------------------
	#if ( ( PGIMX_SERIAL == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL ) && ( PGIMX_SERIAL_DEBUG_TO_LCD_PCD8544 == PGX_ENABLE ) )

		#if ( PGIMX_SERIAL == PGX_ENABLE ) && defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#if ( PGIMX_FONT == PGX_DISABLE )
				#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must enable FONT module as required by SERIAL debug
				#ifndef		PGX_EXIT_ON_ERROR
					#define		PGX_EXIT_ON_ERROR
				#endif
			#endif
			#if ( PGIMX_FONT_5X8 == PGX_NOT_INCLUDE )
				#warning	PicGIMX >>> ERROR !!! >>> Core >>> You must include 5X8 font as required by SERIAL debug
				#ifndef		PGX_EXIT_ON_ERROR
					#define		PGX_EXIT_ON_ERROR
				#endif
			#endif
		#endif
	#endif
	
	//------------------------------------------------------------------------------
	//		C O N F L I C T   M A N A G E M E N T
	//------------------------------------------------------------------------------
	#if ( PGIMX_BOARD == PGX_BOARD_A )
		#if ( PGX_PIN_NUMBER != 28 )
			#warning	PicGIMX >>> ERROR !!! >>> Board A  >>> You are using an MCU NOT COMPATIBLE with Board A.
			#warning	PicGIMX >>> ERROR !!! >>> Continue >>> Board A can only support MCU DIL with 28 Pin.
			#ifndef	PGX_EXIT_ON_ERROR
				#define	PGX_EXIT_ON_ERROR
			#endif
         #endif
    #endif

	#if ( ( PGIMX_SPI == PGX_ENABLE ) && ( PGIMX_I2C == PGX_ENABLE ) )
		#error	PicGIMX >>> ERROR !!! >>> MSSP HW module >>> Hardware conflict.
		#error	PicGIMX >>> ERROR !!! >>> Continue       >>> Currently it is not possible to use both modules at the same time.
		#ifndef	PGX_EXIT_ON_ERROR
			#define	PGX_EXIT_ON_ERROR
		#endif
    #endif
	
#endif /* _PGIMX_MODULE_SETUP_H_ */
 
 
 