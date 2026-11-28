/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_module_setup_public.h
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
		\file		pgx_module_setup_public.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		Enables or disables individual modules.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This file is defined as public and therefore must be edited for proper configuration of the library.
*/

#ifndef _PGIMX_MODULE_SETUP_PUBLIC_H_
	#define	_PGIMX_MODULE_SETUP_PUBLIC_H_

	//================================================================================================================
	//		S O F T W A R E   G E N E R A L
	//================================================================================================================
	#ifndef PGIMX_ERROR
		#define PGIMX_ERROR								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_CAL_DELAY
		#define PGIMX_CAL_DELAY							PGX_ENABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_FTOA
		#define PGIMX_FTOA								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_GCP
		#define	PGIMX_GCP								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_SSP
		#define	PGIMX_SSP								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_GKH32
		#define	PGIMX_GKH32								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_PRS
		#define	PGIMX_PRS								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_FONT
		#define	PGIMX_FONT								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_ENDIAN
		#define	PGIMX_ENDIAN								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	
	//================================================================================================================
	//		S O F T W A R E   D E V I C E
	//================================================================================================================
	#ifndef PGIMX_3WIRE
		#define PGIMX_3WIRE								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	
	//================================================================================================================
	//		S O F T W A R E   P R O G R A M M I N G
	//================================================================================================================
	#ifndef PGIMX_FLASH
		#define	PGIMX_FLASH								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_FLASH_LVP
		#define PGIMX_FLASH_LVP							PGX_ENABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_EE
		#define PGIMX_EE									PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	
	//================================================================================================================
	//		H A R D W A R E   I N T E R N A L
	//================================================================================================================
	#ifndef PGIMX_EVENTS
		#define PGIMX_EVENTS								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_AD_CONVERTER
		#define PGIMX_AD_CONVERTER						PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_SPI
		#define PGIMX_SPI								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_I2C
		#define PGIMX_I2C								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_TIMER
		#define PGIMX_TIMER								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_PWM
		#define PGIMX_PWM								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_SERIAL
		#define PGIMX_SERIAL								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	
	//================================================================================================================
	//		H A R D W A R E   E X T E R N A L
	//================================================================================================================
	#ifndef PGIMX_LCD_HD44780
		#define PGIMX_LCD_HD44780						PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_LCD_PCD8544
		#define PGIMX_LCD_PCD8544						PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_BUZZER
		#define PGIMX_BUZZER								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_SENSOR
		#define PGIMX_SENSOR								PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_RTC_DS1302
		#define	PGIMX_RTC_DS1302							PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_EXTERNAL_MEMORY
		#define	PGIMX_EXTERNAL_MEMORY					PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_AMG88XX
		#define	PGIMX_AMG88XX							PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	#ifndef PGIMX_DDS_AD9851
		#define	PGIMX_DDS_AD9851							PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	
	//================================================================================================================
	//		H A R D W A R E   G K R I P T
	//================================================================================================================
	#ifndef PGIMX_ENCODER
		#define PGIMX_ENCODER							PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
	#endif
	
	
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   E R R O R   H A N D L E R
	//----------------------------------------------------------------------------------------------------------------
	#if ( PGIMX_ERROR == PGX_ENABLE )
		#define	PGX_ERROR_LED_PRESENT				PGX_NO				//!< Must be: PGX_YES || PGX_NO
		#define	PGX_ERROR_LCD_PRESENT				PGX_NO				//!< Must be: PGX_NO  || PGX_HD44780
	#endif

	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   C A L - D E L A Y
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.

	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   F T O A
	//----------------------------------------------------------------------------------------------------------------
	#if ( PGIMX_FTOA == PGX_ENABLE )
		#define	PGX_FTOA_PRINT_SIGN_PLUS				PGX_NO				//!< Must be: PGX_YES || PGX_NO
		#define	PGX_FTOA_PRINT_SIGN_MINUS			PGX_YES				//!< Must be: PGX_YES || PGX_NO
	#endif
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   G C P
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   S S P
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
		
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   G K H 3 2	
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   P R S
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   F O N T
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   3 W I R E
	//----------------------------------------------------------------------------------------------------------------
	#if ( PGIMX_3WIRE == PGX_ENABLE )
		#define PGX_3WIRE_DIRECTION_INPUT			PGX_LSB_FIRST		//!< Must be: PGX_MSB_FIRST || PGX_LSB_FIRST
		#define PGX_3WIRE_DIRECTION_OUTPUT			PGX_LSB_FIRST		//!< Must be: PGX_MSB_FIRST || PGX_LSB_FIRST
	#endif

	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   E V E N T S
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   A D - C O N V E R T E R
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   S P I
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   E E
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   T I M E R
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   P W M 
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   S E R I A L
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   L C D - H D 4 4 7 8 0
	//----------------------------------------------------------------------------------------------------------------
	#if ( PGIMX_LCD_HD44780 == PGX_ENABLE )
		#define	PGX_LCD_HD44780_COLUMNS				16					//!< Number of columns of the display
		#define	PGX_LCD_HD44780_LINES				2					//!< Number of lines of the display
		#define	PGX_LCD_HD44780_BUSY_FLAG			PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_BUSY_DELAY			1					//!< Waiting time for display processing in micro-seconds [us]
		#define	PGX_LCD_HD44780_LINE_0_ADDRESS		0x00				//!< Address (default 0x00) for the line number 1. Must be : PGX_MISSING if there is not.
		#define	PGX_LCD_HD44780_LINE_1_ADDRESS		0X40				//!< Address (default 0x40) for the line number 2. Must be : PGX_MISSING if there is not.
		#define	PGX_LCD_HD44780_LINE_2_ADDRESS		PGX_MISSING			//!< Address (default 0x00) for the line number 3. Must be : PGX_MISSING if there is not.
		#define	PGX_LCD_HD44780_LINE_3_ADDRESS		PGX_MISSING			//!< Address (default 0x40) for the line number 4. Must be : PGX_MISSING if there is not.
		#define	PGX_LCD_HD44780_BL_0_ENABLE			PGX_ENABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_BL_1_ENABLE			PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_BL_2_ENABLE			PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_BL_3_ENABLE			PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_BL_0_ENABLE_LOGIC	PGX_POSITIVE			//!< Must be: PGX_POSITIVE || PGX_NEGATIVE
		#define	PGX_LCD_HD44780_BL_1_ENABLE_LOGIC	PGX_POSITIVE			//!< Must be: PGX_POSITIVE || PGX_NEGATIVE
		#define	PGX_LCD_HD44780_BL_2_ENABLE_LOGIC	PGX_POSITIVE			//!< Must be: PGX_POSITIVE || PGX_NEGATIVE
		#define	PGX_LCD_HD44780_BL_3_ENABLE_LOGIC	PGX_POSITIVE			//!< Must be: PGX_POSITIVE || PGX_NEGATIVE
		#define	PGX_LCD_HD44780_SPLASH_FULL_0_EN		PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_SPLASH_FULL_1_EN		PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_SPLASH_FULL_2_EN		PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_SPLASH_FULL_3_EN		PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_SPLASH_FULL_DELAY	1					//!< Show time of splash in seconds [s] || 0 = do not clear
		#define	PGX_LCD_HD44780_SPLASH_SLIDE_0_EN	PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_SPLASH_SLIDE_1_EN	PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_SPLASH_SLIDE_2_EN	PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_SPLASH_SLIDE_3_EN	PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define	PGX_LCD_HD44780_SPLASH_SLIDE_SPEED	1					//!< Slowdown time of slider in milli-seconds [ms]
	#endif

	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |	L C D _ P C D 8 5 4 4 
	//----------------------------------------------------------------------------------------------------------------
	#if ( PGIMX_LCD_PCD8544 == PGX_ENABLE )
		#define	PGX_PCD8544_DATA			    		1
		#define	PGX_PCD8544_COMMAND			    	0
		
		#define	PGX_PCD8544_CONFIGURATION			0x08
		#define	PGX_PCD8544_FUNCTION					0x20
		#define	PGX_PCD8544_ADDRESS_Y				0x40
		#define	PGX_PCD8544_ADDRESS_X				0x80
		#define	PGX_PCD8544_EXT_TEMP_CONTROL			0x04
		#define	PGX_PCD8544_EXT_BIAS_CONTROL			0x10
		#define	PGX_PCD8544_EXT_SET_VOP		    	0x80
	#endif
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   B U Z Z E R
	//----------------------------------------------------------------------------------------------------------------
	#if ( PGIMX_BUZZER == PGX_ENABLE )
		#define PGX_BEEP_LONG						100					//!< Defines the long duration of the beep
		#define	PGX_BEEP_SHORT						40					//!< Defines the short duration of the beep
		#define	PGX_BEEP_HIGH						1					//!< Defines the high tone of the beep
		#define	PGX_BEEP_MID							3					//!< Defines the mean tone of the beep
		#define	PGX_BEEP_LOW							7					//!< Defines the low tone of the beep
	#endif
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   S E N S O R
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   R T C _ D S 1 3 0 2
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.

	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   E X T E R N A L   M E M O R Y
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.
	
	//----------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   E N C O D E R
	//----------------------------------------------------------------------------------------------------------------
	//Nothing to configure here.

	//-------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   D D S _ A D 9 8 5 1 
	//-------------------------------------------------------------------------------------------------------------
	#if ( PGIMX_DDS_AD9851 == PGX_ENABLE )
		#define	PGX_DDS_AD9851_DATA_MODE				PGX_SERIAL			//!< Must be: PGX_SERIAL || PGX_PARALLEL
		#define PGX_DDS_AD9851_CLOCK_REF				29999989.0			//!< External oscillator value [Hz] (without multiplier)
		#define PGX_DDS_AD9851_MULTIPLIER			PGX_ENABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE (Internal 6X PLL)
		#define PGX_DDS_AD9851_INIT_FREQ				0.0					//!< Init frequency [Hz] (default is '0.0')
		//#define PGX_DDS_AD9851_INIT_PHASE			0					//!< Init phase (default is '0')
	#endif

	//-------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   F L A S H   ( Self-Programming )
	//-------------------------------------------------------------------------------------------------------------
	#if ( PGIMX_FLASH == PGX_ENABLE )
		#define	PGX_FLASH_SIZE_WRITE_BLOCK			64					//!< Programming block byte size ( = #Holding Register).	
		#define	PGX_FLASH_SIZE_ERASE_BLOCK			64					//!< Erasing block byte size.	
	#endif

	//-------------------------------------------------------------------------------------------------------------
	//		S O F T W A R E   C O N F I G   |   F L A S H   L V P   ( ICSP-LVP-Programmer )
	//-------------------------------------------------------------------------------------------------------------
	#if ( PGIMX_FLASH_LVP == PGX_ENABLE )
		#define	PGX_FLASH_LVP_PGD_TRIS				T_B0				//!< ICSP Data I/O forward target PGD pin
		#define	PGX_FLASH_LVP_PGC_TRIS				T_B1				//!< ICSP Clock forward target PGC pin
		#define	PGX_FLASH_LVP_PGM_TRIS				T_B2				//!< ICSP PGM forward target PGM pin
		#define	PGX_FLASH_LVP_RST_TRIS				T_B3				//!< ICSP MLCR forward target MCLR pin

		#define	PGX_FLASH_LVP_PGD_LAT				L_B0				//!< ICSP Data I/O forward target PGD pin
		#define	PGX_FLASH_LVP_PGC_LAT				L_B1				//!< ICSP Clock forward target PGC pin
		#define	PGX_FLASH_LVP_PGM_LAT				L_B2				//!< ICSP PGM forward target PGM pin
		#define	PGX_FLASH_LVP_RST_LAT				L_B3				//!< ICSP MLCR forward target MCLR pin

		#define	PGX_FLASH_LVP_PGD_PORT				P_B0				//!< ICSP Data I/O forward target PGD pin
		#define	PGX_FLASH_LVP_PGC_PORT				P_B1				//!< ICSP Clock forward target PGC pin
		#define	PGX_FLASH_LVP_PGM_PORT				P_B2				//!< ICSP PGM forward target PGM pin
		#define	PGX_FLASH_LVP_RST_PORT				P_B3				//!< ICSP MLCR forward target MCLR pin

		#endif

#endif 



