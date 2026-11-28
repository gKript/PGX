/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx.h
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
		\file		pgx.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		This is the file to include in each file you compile in your project, except the one that contains the \b main() function.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_INCLUDES_H_
	#define _PGIMX_INCLUDES_H_
	/*!
		rief		To correctly initialize the PGX environment: call it first in main().
	*/
	void pgx_initialize( void );

//    #pragma warning disable 520

	#include "pgx_compiler.h"		//!< compiler detection: MPLAB C18 or MPLAB XC8 (error for any other)
	#include "pgx_config.h"		//!< configuration written by the PicGIMX Builder (default copy: nothing generated)

//    #include <xc.h>					//!< XC8: included by pgx_compiler.h
	#include <stdio.h>
	#include <stdlib.h>
	#include <stdarg.h>
	#include <string.h>
	#include <math.h>
	
	#include "pgx_version.h"
	#include "pgx_custom_type.h"
	#include "pgx_define.h"
	#include "pgx_module_setup.h"
	#include "pgx_hardware_setup_public.h"
	#include "pgx_selective_compiling_setup.h"	//load second last
	#include "pgx_selective_compiling.h"		//load last
	
	//-------------------------------------------------------------------------------
	//    I N C L U S I O N S
	//-------------------------------------------------------------------------------


	//---[ Board A ]---
	#if ( PGIMX_BOARD != PGX_BOARD_USER_DEFINED )
		#if ( PGIMX_BOARD == PGX_BOARD_A )
			#include "pgx_board_setup_a.h"
			#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
				#warning	PicGIMX >>> Board A >>> Defined
			#endif
		#endif
		#if ( PGIMX_BOARD == PGX_BOARD_EXPERIENCE )
			#include "pgx_board_setup_experience.h"
			#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
				#warning	PicGIMX >>> Experience Board >>> Defined
			#endif
		#endif
	#endif
	//---[ END Board A ]---

	
	//---[ Error ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_ERROR
		#define		PGIMX_ERROR		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_ERROR
		#define		PGIMX_ERROR		PGX_DISABLE
	#endif
	#if ( PGIMX_ERROR == PGX_ENABLE )
/*
		enum _pgmodules_code_enum {
			PGX_ADC,
			PGX_BUZZER,
			PGX_DELAY,
			//PGX_CONSTANTS,
			PGX_EE,
			PGX_ENCODER,
			PGX_EXT_MEM,
			PGX_EZFUSE,
			PGX_FONT,
			PGX_INTERRUTPS,
			PGX_LCD_9340,
			PGX_LCD_HD44780,
			PGX_LCD_5110,
			PGX_LCD_PCD8544,
			PGX_PWM,
			PGX_SERIAL,
			PGX_SPI,
			PGX_TIMER,
			PGX_FTOA,
			PGX_SENSOR,
			PGX_RTC_DS1302,
			PGX_3WIRE,
			PGX_GCP,
			PGX_SSP,
			PGX_GKH32,
			PGX_PRS,
			PGX_AD9851
		};
*/
		#include "pgx_error.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> ERROR module >>> Loaded
		#endif
	#endif
	//---[ END Error ]---


	//---[ Calibrated Delay ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_CAL_DELAY
		#define		PGIMX_CAL_DELAY		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_CAL_DELAY
		#define		PGIMX_CAL_DELAY		PGX_DISABLE
	#endif
	#if ( PGIMX_CAL_DELAY == PGX_ENABLE )
        #define	_XTAL_FREQ              PGX_CLOCK_HZ		//!< XC8 wants Hz (PGX_CLOCK is in MHz)
		#include "pgx_caldelay.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> DELAY module >>> Loaded
		#endif
	#else
		#include "pgx_compiler.h"		//!< delay functions provided there
	#endif
	//---[ END Calibrated Delay ]---
	
	
	//---[ Buzzer ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_BUZZER
		#define		PGIMX_BUZZER		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_BUZZER
		#define		PGIMX_BUZZER		PGX_DISABLE
	#endif
	#if ( PGIMX_BUZZER == PGX_ENABLE )
	
		#include "pgx_buzzer.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> BUZZER module >>> Loaded
		#endif
	#endif
	//---[ END Buzzer ]---
	
	
	//---[ Interrupts ]---
	#if defined( PGX_DOXYGEN )
	
		#undef		PGIMX_EVENTS
		#undef		PGX_EVENT_SET_INT0	
		#undef		PGX_EVENT_SET_INT1	
		#undef		PGX_EVENT_SET_INT2	
		#undef		PGX_EVENT_SET_TMR0	
		#undef		PGX_EVENT_SET_TMR1	
		#undef		PGX_EVENT_SET_TMR2	
		#undef		PGX_EVENT_SET_RB0	
		#undef		PGX_EVENT_SET_AD		
		#undef		PGX_EVENT_SET_USARTRC      
		#undef		PGX_EVENT_SET_USARTTX      
		#undef		PGX_EVENT_SET_SSP	
		#undef		PGX_EVENT_SET_CCP1	
		#undef		PGX_EVENT_SET_CCP2	
		#undef		PGX_EVENT_SET_OSCF	
		#undef		PGX_EVENT_SET_CM		
		#undef		PGX_EVENT_SET_EE		
		#undef		PGX_EVENT_SET_BCL	

		#define		PGIMX_EVENTS			PGX_ENABLE
		#define		PGX_EVENT_SET_INT0			PGX_ENABLE
		#define		PGX_EVENT_SET_INT1			PGX_ENABLE
		#define		PGX_EVENT_SET_INT2			PGX_ENABLE
		#define		PGX_EVENT_SET_TMR0		PGX_ENABLE
		#define		PGX_EVENT_SET_TMR1		PGX_ENABLE
		#define		PGX_EVENT_SET_TMR2		PGX_ENABLE
		#define		PGX_EVENT_SET_RB0			PGX_ENABLE
		#define		PGX_EVENT_SET_AD			PGX_ENABLE
		#define		PGX_EVENT_SET_USARTRC	PGX_ENABLE
		#define		PGX_EVENT_SET_USARTTX	PGX_ENABLE
		#define		PGX_EVENT_SET_SSP			PGX_ENABLE
		#define		PGX_EVENT_SET_CCP1		PGX_ENABLE
		#define		PGX_EVENT_SET_CCP2		PGX_ENABLE
		#define		PGX_EVENT_SET_OSCF		PGX_ENABLE
		#define		PGX_EVENT_SET_CM			PGX_ENABLE
		#define		PGX_EVENT_SET_EE			PGX_ENABLE
		#define		PGX_EVENT_SET_BCL			PGX_ENABLE
	
	
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_EVENTS
		#define		PGIMX_EVENTS		PGX_DISABLE
	#endif
	
	//--------------------------------------------------
	#if ( PGIMX_EVENTS == PGX_ENABLE )

//		#include <portb.h>      //kmod
		#include "pgx_event.h"
//		#include "pgx_interrupt_callbacks.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> IRQ module >>> INTERRUPTS handle module loaded
			#if	( PGX_SUGGESTION == PGX_ENABLE )
				#warning PicGIMX >>> Note >>> Hint >>> See the documentation to know how initialize interrupts you want to manage.
			#endif
		#endif
	#else
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE ) && ( PGX_SUGGESTION == PGX_ENABLE )
			#warning	PicGIMX >>> Note >>> INTERRUPTS disabled
			#warning    PicGIMX >>> Note >>> Hint >>> Keep in mind that PicGim offers a very simple way to use them. See the documentation.
		#endif
	#endif
	//---[ END Interrupts ]---
	
	
	//---[ AD-Converter ]---
	#if defined( PGX_DOXYGEN )
	
		#undef		PGIMX_AD_CONVERTER
		#define		PGIMX_AD_CONVERTER		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_AD_CONVERTER
		#define		PGIMX_AD_CONVERTER		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_AD_CONVERTER == PGX_ENABLE )
		#include "pgx_adc.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> ADC module >>> Loaded
		#endif
	#endif
	//---[ END AD-Converter ]---
	
	
	//---[ Spi ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_SPI
		#define		PGIMX_SPI		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_SPI
		#define		PGIMX_SPI		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_SPI == PGX_ENABLE )
		#include <spi.h>
		#include "pgx_spi.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> SPI module >>> Loaded
		#endif
	#endif
	//---[ END Spi ]---
	
	
	//---[ I2C ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_I2C
		#define		PGIMX_I2C		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_I2C
		#define		PGIMX_I2C		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_I2C == PGX_ENABLE )
		#include <i2c.h>
		#include "pgx_i2c.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> I2C module >>> Loaded
		#endif
	#endif
	//---[ END I2C ]---
	
	
	//---[ EE ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_EE
		#define		PGIMX_EE		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_EE
		#define		PGIMX_EE		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_EE == PGX_ENABLE )
		#include "pgx_ee.h"
		#if defined( __18F97J60 )
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> You have requested the EE module but this MCU [ 18F97J60 ] have not the EEPROM on board. Please disable the module EE in "pgx_module_setup_public.h"
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#else
			#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
				#warning	PicGIMX >>> EE module >>> Loaded
			#endif
		#endif
	#endif
	//---[ END EE ]---
	
	
	//---[ Timer ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_TIMER
		#define		PGIMX_TIMER		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_TIMER
		#define		PGIMX_TIMER		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_TIMER == PGX_ENABLE )
//		#include <plib/timers.h>         //kmod
		#include "pgx_timer.h"
		#if ( PGIMX_TIMER_0 != PGX_DISABLE )
			#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
				#warning	PicGIMX >>> TIMER 0 module >>> Loaded
			#endif
		#endif
		#if ( PGIMX_TIMER_1 != PGX_DISABLE )
			#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
				#warning	PicGIMX >>> TIMER 1 module >>> Loaded
			#endif
		#endif
		#if ( PGIMX_EVENTS == PGX_DISABLE )
			#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE ) && ( PGX_SUGGESTION == PGX_ENABLE )
				#warning	PicGIMX >>> TIMER module >>> Hint >>> Enabled without interrupt. Keep in mind PicGIMX is able to handle interrupts very easily.
			#endif
		#endif
	#endif
	//---[ END Timer ]---
	
	
	//---[ Pwm ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_PWM
		#define		PGIMX_PWM		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_PWM
		#define		PGIMX_PWM		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_PWM == PGX_ENABLE )
//		#include <pwm.h>        //kmod
		#include "pgx_pwm.h"
		#if defined( __24FJ256GB110 )
			#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
				#warning	PicGIMX >>> ERROR !!! >>> Core >>> You have requested the PWM module but it is NOT YET SUPPORTED with this MCU. \
								Please disable this module in "pgx_module_setup_public.h"
				#ifndef		PGX_EXIT_ON_ERROR
					#define		PGX_EXIT_ON_ERROR
				#endif
			#endif
		#endif
		//--------------------------------------------------
		#if defined( PGX_DOXYGEN )
			#undef		PGIMX_PWM_1
			#define		PGIMX_PWM_1		PGX_ENABLE
		#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
			#undef		PGIMX_PWM_1
			#define		PGIMX_PWM_1		PGX_DISABLE
		#endif
		//--------------------------------------------------
		#if ( PGIMX_PWM_1 == PGX_ENABLE )
		
			#if defined( _GIM_H_ ) && ( PGX_PWM_1_MODE == PGX_NONE )
				#warning	PicGIMX >>> ERROR !!! >>> Core >>> Sorry, module NOT PRESENT in this MCU. Please disable it in "pgx_pwm_setup_public.h"
				#ifndef		PGX_EXIT_ON_ERROR
					#define		PGX_EXIT_ON_ERROR
				#endif
			#else
				#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
					#warning	PicGIMX >>> PWM 1 module >>> Loaded
				#endif
				#if defined( _GIM_H_ ) && ( PGX_PWM_1_MODE != PGX_ENHANCED ) && ( PGX_PWM_1_ENHANCED == PGX_ENABLE )
					#warning	PicGIMX >>> ERROR !!! >>> Core >>> Sorry, ENHANCED mode NOT SUPPORTED.	Please disable it in "pgx_pwm_setup_public.h"
					#ifndef		PGX_EXIT_ON_ERROR
						#define		PGX_EXIT_ON_ERROR
					#endif
				#endif
				#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_ENHANCED == PGX_ENABLE )
					#if ( PGX_PWM_1_OUT_CONF != SINGLE_OUT )
						#warning	PicGIMX >>> PWM 1 module >>> ENHANCED mode enabled
						#if ( PGX_PWM_AUTO_SHUTDOWN == PGX_ENABLE )
							#warning	PicGIMX >>> PWM 1 module >>> AUTO-SHUTDOWN feature enabled
						#endif
					#else
						#warning	PicGIMX >>> PWM 1 module >>> ENHANCED mode is disabled in SINGLE mode
						#if ( PGX_PWM_AUTO_SHUTDOWN == PGX_ENABLE )
							#warning	PicGIMX >>> PWM 1 module >>> AUTO-SHUTDOWN feature is disabled in SINGLE mode
						#endif
					#endif
				#endif
				#if defined( _GIM_H_ )&& ( PGX_VERBOSE == PGX_ENABLE ) && ( PGX_SUGGESTION == PGX_ENABLE ) && \
					( PGX_PWM_1_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_ENHANCED == PGX_DISABLE )
					
					#warning	PicGIMX >>> PWM 1 module >>> Hint >>> Keep in mind that this module supports the ENHANCED mode
				#endif
			#endif
		#endif
		//--------------------------------------------------
		#if defined( PGX_DOXYGEN )
			#undef		PGIMX_PWM_2
			#define		PGIMX_PWM_2		PGX_ENABLE
		#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
			#undef		PGIMX_PWM_2
			#define		PGIMX_PWM_2		PGX_DISABLE
		#endif
		//--------------------------------------------------
		#if ( PGIMX_PWM_2 == PGX_ENABLE )
		
			#if defined( _GIM_H_ ) && ( PGX_PWM_2_MODE == PGX_NONE )
				#warning	PicGIMX >>> ERROR !!! >>> Core >>> Sorry, module NOT PRESENT in this MCU. Please disable it in "pgx_pwm_setup_public.h"
				#ifndef		PGX_EXIT_ON_ERROR
					#define		PGX_EXIT_ON_ERROR
				#endif
			#else
				#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
					#warning	PicGIMX >>> PWM 2 module >>> Loaded
				#endif
				#if defined( _GIM_H_ ) && ( PGX_PWM_2_MODE != PGX_ENHANCED ) && ( PGX_PWM_2_ENHANCED == PGX_ENABLE )
					#warning	PicGIMX >>> ERROR !!! >>> Core >>> Sorry, ENHANCED mode NOT SUPPORTED. Please disable it in "pgx_pwm_setup_public.h"
					#ifndef		PGX_EXIT_ON_ERROR
						#define		PGX_EXIT_ON_ERROR
					#endif
				#endif
				#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_2_ENHANCED == PGX_ENABLE )
					#if ( PGX_PWM_2_OUT_CONF != SINGLE_OUT )
						#warning	PicGIMX >>> PWM 2 module >>> ENHANCED mode enabled
						#if ( PGX_PWM_AUTO_SHUTDOWN == PGX_ENABLE )
							#warning	PicGIMX >>> PWM 2 module >>> SHUTDOWN feature enabled
						#endif
					#else
						#warning	PicGIMX >>> PWM 2 module >>> ENHANCED mode is disabled in SINGLE mode
						#if ( PGX_PWM_AUTO_SHUTDOWN == PGX_ENABLE )
							#warning	PicGIMX >>> PWM 2 module >>> SHUTDOWN feature is disabled in SINGLE mode
						#endif
					#endif
				#endif
				#if defined( _GIM_H_ )&& ( PGX_VERBOSE == PGX_ENABLE ) && ( PGX_SUGGESTION == PGX_ENABLE ) && \
					( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_2_ENHANCED == PGX_DISABLE )
					#warning	PicGIMX >>> PWM 2 module >>> Hint >>> Keep in mind that this module supports the ENHANCED mode
				#endif
			#endif
		#endif
//		#if	defined( _GIM_H_ ) && \
//			( ( ( PGIMX_PWM_1 == PGX_ENABLE ) && ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) \
//			&& ( PGX_PWM_1_OUT_CONF == HALF_OUT ) ) || ( ( PGIMX_PWM_2 == PGX_ENABLE ) && ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) \
//			&& ( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_2_OUT_CONF == HALF_OUT ) ) )

		#if	defined( _GIM_H_ )
			#if ( ( PGIMX_PWM_1 == PGX_ENABLE ) && ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF == HALF_OUT ) ) || \
				( ( PGIMX_PWM_2 == PGX_ENABLE ) && ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_2_OUT_CONF == HALF_OUT ) )			

				#if ( ( PGX_PWM_DEAD_TIME * PGX_CLOCK_HZ ) > ( PGX_TCYCLEPERI * 0x7F * 1000000UL ) )		// dead time [us] > ( 1 / PGX_CLOCK [MHz] ) * PGX_TCYCLEPERI * 0x7F, in integers
//				#if ( PGX_PWM_DEAD_TIME > ( PGX_TCYCLEPERI * 0x7F / ( PGX_CLOCK / 1000000 ) ) )
					#warning	PicGIMX >>> ERROR !!! >>> Core >>> Dead-time is too long. Please decrease the value in "pgx_pwm_setup_public.h"
					#ifndef		PGX_EXIT_ON_ERROR
						#define		PGX_EXIT_ON_ERROR
					#endif
				#else
					#warning	PicGIMX >>> PWM module >>> Set DEAD-TIME
				#endif
			#endif
		#endif
		#if	defined( _GIM_H_ ) && ( PGX_SUGGESTION == PGX_ENABLE ) && ( PGIMX_PWM_DC_RESOLUTION_MAX_CALC == PGX_ENABLE ) && \
			( ( PGIMX_PWM_1 == PGX_ENABLE ) || ( PGIMX_PWM_2 == PGX_ENABLE ) )
			#warning	PicGIMX >>> PWM module >>> Enabled duty-cycle resolution max calculation [bit]
		#endif	
	#endif
	//---[ END Pwm ]---
	
	
	//---[ Lcd HD44780 ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_LCD_HD44780
		#define		PGIMX_LCD_HD44780		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_LCD_HD44780
		#define		PGIMX_LCD_HD44780		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_LCD_HD44780 == PGX_ENABLE )
		#include "pgx_lcd_hd44780.h"
		#if ( ( PGX_LCD_HD44780_BUSY_FLAG == PGX_ENABLE ) && ( PGX_LCD_HD44780_RW_PRESENT == PGX_NO ) )
			#error	PicGIMX >>> LCD HD44780 module >>> Can not read busy flag, because writing pin is not used!
		#endif
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> LCD HD44780 module >>> Loaded
		#endif
	#endif
	//---[ END Lcd HD44780 ]---
	

	
	
	//---[ Lcd PCD8544 ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_LCD_PCD8544
		#define		PGIMX_LCD_PCD8544		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_LCD_PCD8544
		#define		PGIMX_LCD_PCD8544		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_LCD_PCD8544 == PGX_ENABLE )
		#include "pgx_lcd_pcd8544.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> LCD PCD8544 module >>> Loaded
			#if ( PGIMX_FONT == PGX_ENABLE )
				#warning	PicGIMX >>> LCD PCD8544 module >>> Fonts enabled and loaded
			#endif
		#endif
	#endif
						// //---[ Lcd 5110 ]---
						// #if defined( PGX_DOXYGEN )
							// #undef		PGIMX_LCD_5110
							// #define		PGIMX_LCD_5110		PGX_ENABLE
						// #elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
							// #undef		PGIMX_LCD_5110
							// #define		PGIMX_LCD_5110		PGX_DISABLE
						// #endif
						// //--------------------------------------------------
						// #if ( PGIMX_LCD_5110 == PGX_ENABLE )
							// #include "pgx_lcd_5110.h"
							
							// #if defined( PGX_5110_VMEM_AMOUNT ) 
								// #undef	PGX_5110_VMEM_AMOUNT
							// #endif
							
							// #define PGX_5110_VMEM_AMOUNT		504
							// #if PGX_MAX_RAM > ( 2.5 * PGX_5110_VMEM_AMOUNT )
								// #if	PGX_LCD_5110_VIDEO_MEMORY == PGX_YES
									// _pgx_Ubuffer vbuff_5110[ PGX_5110_VMEM_AMOUNT ];
									// #if defined( _GIM_H )
										// #if ( PGX_VERBOSE == PGX_ENABLE )
											// #warning	PicGIMX: This amount of allocated RAM ( 504 Bytes ) may cause errors during linking. Use the correct file LKR equipped by PicGIMX relating to the selected MCU.
										// #endif
									// #endif
								// #else
									// #if defined( _GIM_H )
										// #if PGX_VERBOSE == PGX_ENABLE && PGX_SUGGESTION == PGX_ENABLE
											// #warning	PicGIMX: This MCU can use the VIDEO BUFFER. Keep on mind.
										// #endif
									// #endif
								// #endif
							// #else
								// #if defined( _GIM_H )
									// #if ( PGX_VERBOSE == PGX_ENABLE )
										// #warning	PicGIMX: Not enough RAM ( PGX_MAX_RAM Bytes ) to use VIDEO BUFFER
									// #endif
								// #endif
							// #endif
							
							// #if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
								// #warning	PicGIMX >>> LCD 5110 module >>> Loaded
							// #endif
						// #endif
						// //---[ END Lcd 5110 ]---
	//---[ END Lcd PCD8544 ]---
	
	
	//---[ Lcd 9340 ]---
//	#if defined( PGX_DOXYGEN )
//		#undef		PGIMX_LCD_9340
//		#define		PGIMX_LCD_9340		PGX_ENABLE
//	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
//		#undef		PGIMX_LCD_9340
//		#define		PGIMX_LCD_9340		PGX_DISABLE
//	#endif
//	//--------------------------------------------------
//	#if ( PGIMX_LCD_9340 == PGX_ENABLE )
//		#include "pgx_font.h"
//		#include "pgx_lcd_9340.h"
//		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
//			#warning	PicGIMX >>> LCD 9340 module >>> Loaded
//			#if ( PGIMX_FONT == PGX_ENABLE )
//				#warning	PicGIMX >>> LCD 9340 module >>> Fonts enabled and loaded
//			#endif
//		#endif
//	#endif
	//---[ END Lcd 9340 ]---
	
	
	//---[ Encoder ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_ENCODER
		#define		PGIMX_ENCODER		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_ENCODER
		#define		PGIMX_ENCODER		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_ENCODER == PGX_ENABLE )
		#include "pgx_encoder.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> ENCODER module >>> Loaded
		#endif
	#endif
	//---[ END Encoder ]---
	
	
	//---[ Serial ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_SERIAL
		#define		PGIMX_SERIAL		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_SERIAL
		#define		PGIMX_SERIAL		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_SERIAL == PGX_ENABLE )
		#include "pgx_usart.h"     //!< EUSART driver written on the registers (XC8); replaces C18 usart.h
		#include "pgx_serial.h"

		//		B A U D R A T E   D E B U G   O U T P U T   T O   P I N
		//( CONFIG ONLY IN SEMI_AUTOMATIC AND AUTOMATIC MODE )
		#define PGIMX_SERIAL_DEBUG_TO_PIN				PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define PGIMX_SERIAL_DEBUG_PIN					L_B3				//!< Output pin for debugging
		#define PGIMX_SERIAL_DEBUG_PIN_TRIS				T_B3				//!< Debugging output pin tris

		//		B A U D R A T E   D E B U G   O U T P U T   T O   B U Z Z E R
		//( CONFIG ONLY IN SEMI_AUTOMATIC AND AUTOMATIC MODE )
		#define PGIMX_SERIAL_DEBUG_TO_BUZZER				PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE

		//		B A U D R A T E   D E B U G   O U T P U T   T O   L C D
		//( CONFIG ONLY IN SEMI_AUTOMATIC AND AUTOMATIC MODE )
		//#define PGIMX_SERIAL_DEBUG_TO_LCD_PCD8544		PGX_ENABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE. It is not yet supported.
		#define PGIMX_SERIAL_DEBUG_TO_LCD_HD44780		PGX_DISABLE			//!< Must be: PGX_ENABLE || PGX_DISABLE

		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> SERIAL module >>> Loaded
			#if ( ( PGX_SUGGESTION == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE == PGX_AUTOMATIC ) )
				#warning	PicGIMX >>> SERIAL module >>> Activated AUTOMATIC mode configuration
			#endif
			#if ( ( PGX_SUGGESTION == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE == PGX_SEMI_AUTOMATIC ) )
				#warning	PicGIMX >>> SERIAL module >>> Activated SEMI-AUTOMATIC mode configuration
			#endif
			#if ( ( PGX_SUGGESTION == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE == PGX_MANUAL ) )
				#warning	PicGIMX >>> SERIAL module >>> Activated MANUAL mode configuration
			#endif
			#if ( ( PGX_SUGGESTION == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL ) )
				#warning	PicGIMX >>> SERIAL module >>> Trying to calculate parameter...
			#endif			
			#if ( PGIMX_SERIAL_DEBUG_TO_PIN == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL )
				#warning	PicGIMX >>> SERIAL module >>> Activated debug output to PIN
			#endif
			#if ( PGIMX_SERIAL_DEBUG_TO_LCD_PCD8544 == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL )
				#warning	PicGIMX >>> SERIAL module >>> Activated debug output to LCD-PCD8544
			#endif
			#if ( PGIMX_SERIAL_DEBUG_TO_LCD_HD44780 == PGX_ENABLE ) && ( PGIMX_SERIAL_BAUDRATE_MODE != PGX_MANUAL )
				#warning	PicGIMX >>> SERIAL module >>> Activated debug output to LCD-HD44780
			#endif
		#endif
	#endif
	//---[ END Serial ]---
	
	
	//---[ External Memory ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_EXTERNAL_MEMORY
		#define		PGIMX_EXTERNAL_MEMORY		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_EXTERNAL_MEMORY
		#define		PGIMX_EXTERNAL_MEMORY		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_EXTERNAL_MEMORY == PGX_ENABLE )
		#include "pgx_external_memory.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> EXTERNAL MEMORY module >>> Loaded
		#endif
	#endif
	//---[ END External Memory ]---

	
//	//---[ Servo ]---
//	#if defined( PGX_DOXYGEN )
//		#undef		PGIMX_SERVO
//		#define		PGIMX_SERVO			PGX_ENABLE
//	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
//		#undef		PGIMX_SERVO
//		#define		PGIMX_SERVO			PGX_DISABLE
//	#endif
//	//--------------------------------------------------
//	#if ( PGIMX_SERVO == PGX_ENABLE )
//		#include "pgx_servo.h"
//		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
//			#warning	PicGIMX >>> SERVO module >>> Loaded
//		#endif
//	#endif
//	//---[ END Servo ]---


	//---[ Ftoa Function]---
	#if ( PGIMX_FTOA == PGX_ENABLE )
		#include "pgx_ftoa.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> FTOA function >>> Included
		#endif
	#endif
	//---[ END Ftoa Function ]---

	
	//---[ Sensor ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_SENSOR
		#define		PGIMX_SENSOR		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_SENSOR
		#define		PGIMX_SENSOR		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_SENSOR == PGX_ENABLE )
		#include "pgx_sensor.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> SENSOR module >>> Loaded
			#if ( ( PGIMX_SENSOR_ADC_REF == PGX_DISABLE ) && ( PGX_USER_SUPPLY_BATTERY	== PGX_YES ) )
				#warning	PicGIMX >>> SENSOR module >>> Hint >>> With the battery power supply (voltage non-constant) it is better to use the ADC-Ref module for the measurement of the true supply voltage.
			#endif
			// Parameter "PGIMX_SENSOR_ADC_REF_VOLT" value check
			#if ( PGIMX_SENSOR_ADC_REF == PGX_ENABLE )
				#if( PGIMX_SENSOR_ADC_REF_MV > PGX_USER_SUPPLY_MV )
					#warning	PicGIMX >>> SENSOR module >>> Reference voltage value too big!
				#endif
				#if( PGIMX_SENSOR_ADC_REF_MV <= 0 )
					#warning	PicGIMX >>> SENSOR module >>> Reference voltage value negative or zero!
				#endif
			#endif
			#if ( ( PGIMX_SENSOR_NTC_USE_ADCREF == PGX_YES ) && ( PGIMX_SENSOR_ADC_REF == PGX_DISABLE ) )
				#warning	PicGIMX >>> SENSOR module >>> ADC-Ref sensor must be enabled to be used with the NTC sensor!
			#endif
			#if ( ( PGIMX_SENSOR_NTC_USE_ADCREF == PGX_YES ) && ( PGIMX_SENSOR_ADC_REF == PGX_ENABLE ) )
				#warning 	PicGIMX >>> SENSOR module >>> Using ADC-Ref sensor to measure the power supply voltage for the NTC sensor.
			#else
				#warning 	PicGIMX >>> SENSOR module >>> Using declared power supply voltage for the NTC sensor.
			#endif
		#endif
	#endif
	//---[ END Sensor ]---

	
	//---[ RTC_DS1302 ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_RTC_DS1302
		#define		PGIMX_RTC_DS1302		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_RTC_DS1302
		#define		PGIMX_RTC_DS1302		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_RTC_DS1302 == PGX_ENABLE )
		#include "pgx_rtc_ds1302.h"
		// E R R O R   C H E C K   B E F O R E   L O A D   M O D U L E
		#if( ( PGX_RTC_DS1302_WR_TIME_ALL == PGX_INCLUDE ) || ( PGX_RTC_DS1302_RD_TIME_ALL == PGX_INCLUDE ) )
			#if( ( PGX_RTC_DS1302_USE_MIN == PGX_EXCLUDE ) || ( PGX_RTC_DS1302_USE_HOUR == PGX_EXCLUDE ) )
				#error	PicGIMX >>> RTC_DS1302 module >>> ERROR !!! >>> Incorrect pgx_selective_compiling_setup.h configuration file. Must be enabled minutes and hours, if you want to use *_ALL functions!
			#endif
		#endif
		#if( ( PGX_RTC_DS1302_WR_DATE_ALL == PGX_INCLUDE ) || ( PGX_RTC_DS1302_RD_DATE_ALL == PGX_INCLUDE ) )
			#if( ( PGX_RTC_DS1302_USE_DAY == PGX_EXCLUDE ) || ( PGX_RTC_DS1302_USE_MONTH == PGX_EXCLUDE ) || ( PGX_RTC_DS1302_USE_YEAR == PGX_EXCLUDE ) )
				#error	PicGIMX >>> RTC_DS1302 module >>> ERROR !!! >>> Incorrect pgx_selective_compiling_setup.h configuration file. Must be enabled day, month and year, if you want to use *_ALL functions!
			#endif
		#endif
		//If all is OK...
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> RTC_DS1302 module >>> Loaded
		#endif	
	#endif
	//---[ END RTC_DS1302 ]---
	
	
	//---[ 3Wire ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_3WIRE
		#define		PGIMX_3WIRE		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_3WIRE
		#define		PGIMX_3WIRE		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_3WIRE == PGX_ENABLE )
		#include "pgx_3wire.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> 3WIRE module >>> Loaded
		#endif
	#endif
	//---[ END 3Wire ]---
	
	
	//---[ GCP ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_GCP
		#define		PGIMX_GCP		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_GCP
		#define		PGIMX_GCP		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( ( ( ( PGX_GCP_BUFFER_RX_01_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_01_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_02_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_02_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_03_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_03_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_04_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_04_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_05_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_05_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_06_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_06_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_07_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_07_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_08_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_08_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_09_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_09_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_10_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_10_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_11_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_11_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_12_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_12_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_13_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_13_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_14_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_14_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_15_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_15_MODE	== PGX_GCP_STRING ) ) || \
			( ( PGX_GCP_BUFFER_RX_16_ENABLE == PGX_ENABLE	) && ( PGX_GCP_BUFFER_RX_16_MODE	== PGX_GCP_STRING ) ) ) && ( PGX_GCP_STATUS_MOD_ENABLE == PGX_DISABLE ) )
	  #warning PicGIMX >>> GCP module >>> Strings need STATUS_MOD enabled.
	#endif
	//If all is OK...
	#if ( PGIMX_GCP == PGX_ENABLE ) 
		#include "pgx_gcp.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> GCP module >>> Loaded
		#endif
	#endif
	//---[ END GCP ]---
	
	
	//---[ SSP ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_SSP
		#define		PGIMX_SSP		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_SSP
		#define		PGIMX_SSP		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_SSP == PGX_ENABLE ) 
		#include "pgx_ssp.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> SSP module >>> Loaded
		#endif
	#endif
	//---[ END SSP ]---
	
	
	//---[ H32 ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_GKH32
		#define		PGIMX_GKH32		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_GKH32
		#define		PGIMX_GKH32		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_GKH32 == PGX_ENABLE ) 
		#include "pgx_gkh32.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> GKH32 module >>> Loaded
		#endif
	#endif
	//---[ END H32 ]---
	
	
	//---[ PRS ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_PRS
		#define		PGIMX_PRS		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_PRS
		#define		PGIMX_PRS		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_PRS == PGX_ENABLE ) 
		#include "pgx_prs.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> PRS module >>> Loaded
		#endif
	#endif
	//---[ END PRS ]---
	

	//---[ FONT ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_FONT
		#define		PGIMX_FONT		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_FONT
		#define		PGIMX_FONT		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_FONT == PGX_ENABLE )
		#include "pgx_font.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> FONT module >>> Loaded
		#endif
	#endif
	//---[ END FONT ]---

	
	//---[ AMG88XX ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_AMG88XX
		#define		PGIMX_AMG88XX		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_AMG88XX
		#define		PGIMX_AMG88XX		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_AMG88XX == PGX_ENABLE )
		#include "pgx_amg88xx.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> AMG88XX module >>> Loaded
		#endif
	#endif
	//---[ END AMG88XX ]---
	
	
	//---[ DDS AD9851 ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_DDS_AD9851
		#define		PGIMX_DDS_AD9851		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_DDS_AD9851
		#define		PGIMX_DDS_AD9851		PGX_DISABLE
	#endif
	#if ( PGIMX_DDS_AD9851 == PGX_ENABLE )
		#include "pgx_dds_ad9851.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> DDS AD9851 module >>> Loaded
		#endif
		//PGX_MISSING cannot be compared by .bits
		// #if ( PGX_DDS_AD9851_DATA_MODE	== PGX_PARALLEL )
			// #if ( PGX_DDS_AD9851_DATABUS_TRIS == PGX_MISSING ) || ( PGX_DDS_AD9851_DATABUS == PGX_MISSING ) 
				// #warning PicGIMX >>> DDS AD9851 module >>> Wrong configuration in parallel mode.
			// #endif
		// #endif
		// #if ( PGX_DDS_AD9851_DATA_MODE == PGX_SERIAL ) 
			// #if ( PGX_DDS_AD9851_SERIAL_DATA_TRIS == PGX_MISSING )  ||  ( PGX_DDS_AD9851_SERIAL_DATA == PGX_MISSING )
				// #warning PicGIMX >>> DDS AD9851 module >>> Wrong configuration in serial mode.
			// #endif
		// #endif
	#endif
	//---[ END DDS AD9851 ]---


	//---[ FLASH ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_FONT
		#define		PGIMX_FONT		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_FONT
		#define		PGIMX_FONT		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_FLASH == PGX_ENABLE )
		#include "pgx_flash.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> FLASH module >>> Loaded
		#endif
	#endif
	//---[ END FLASH ]---


	//---[ ENDIAN ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_FONT
		#define		PGIMX_FONT		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_FONT
		#define		PGIMX_FONT		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_ENDIAN == PGX_ENABLE )
		#include "pgx_endian.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> ENDIAN module >>> Loaded
		#endif
	#endif
	//---[ END ENDIAN ]---


	//---[ FLASH LVP ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGIMX_FONT
		#define		PGIMX_FONT		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGIMX_FONT
		#define		PGIMX_FONT		PGX_DISABLE
	#endif
	//--------------------------------------------------
	#if ( PGIMX_FLASH_LVP == PGX_ENABLE )
		#include "pgx_flash_lvp.h"
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			#warning	PicGIMX >>> FLASH LVP module >>> Loaded
		#endif
	#endif
	//---[ END FLASH LVP ]---


	//------------------------------------------------------------------------------
	//		E R R O R   M A N A G E M A N T
	//------------------------------------------------------------------------------
	
	#if defined( PGX_EXIT_ON_ERROR ) 
		#error	PicGIMX >>> ERROR !!! >>> Core >>> PicGIMX has stopped compiling due to errors in configuration
	#endif
	
#endif


