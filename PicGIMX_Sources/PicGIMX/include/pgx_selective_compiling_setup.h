/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_selective_compiling.h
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

/*!		\file		pgx_selective_compiling.h
		\version	0.6-0
		\date		2002 - 2016
		\brief		
		\details	
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
*/

#ifndef _PGIMX_SELECTIVE_COMPILING_H_
	#define _PGIMX_SELECTIVE_COMPILING_H_
	
	//==============================================================================
	//		LCD_HD44780  -  S e l e c t i v e   c o m p i l i n g
	//==============================================================================
	#if ( PGIMX_LCD_HD44780 == PGX_ENABLE )
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( manual )
		//------------------------------------------------------------------------------------------------------------
		//pgx_lcd_hd44780_char_generator()
		#define	PGX_LCD_HD44780_CHAR_GENERATOR					PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_lcd_hd44780_put_p_char()
		#define	PGX_LCD_HD44780_PUT_P_CHAR						PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		#define	PGX_LCD_HD44780_PUT_CHAR						PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE (PGX 2021 switch, kept for parity)
		
		//pgx_lcd_hd44780_put_byte()
		#define	PGX_LCD_HD44780_PUT_BYTE							PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_lcd_hd44780_put_p_byte()
		#define	PGX_LCD_HD44780_PUT_P_BYTE						PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_lcd_hd44780_write_string_rom()
		#define	PGX_LCD_HD44780_WRITE_STRING_ROM					PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_lcd_hd44780_write_p_string()
		#define	PGX_LCD_HD44780_WRITE_P_STRING					PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_lcd_hd44780_write_p_string_flash()
		#define	PGX_LCD_HD44780_WRITE_P_STRING_FLASH				PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_lcd_hd44780_write_p_string_rom()
		#define	PGX_LCD_HD44780_WRITE_P_STRING_ROM				PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_lcd_hd44780_write_p_string_flash_rom()
		#define	PGX_LCD_HD44780_WRITE_P_STRING_FLASH_ROM			PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_lcd_hd44780_write_p_int()
		#define	PGX_LCD_HD44780_WRITE_P_INT						PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_lcd_hd44780_write()
		#define	PGX_LCD_HD44780_WRITE							PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( semi-automatic )
		//------------------------------------------------------------------------------------------------------------
		//pgx_lcd_hd44780_write_p_char()
		#define	PGX_LCD_HD44780_WRITE_P_CHAR						PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		#define	PGX_LCD_HD44780_PRINT_DELAY					PGX_EXCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE. INCLUDE = wait 1 ms after each character written (for LCDs that do not show the busy flag). EXCLUDE = use the busy flag only (default)
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS ARE AUTOMATICALLY DISABLED IF NOT REQUIRED:
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	pgx_lcd_hd44780_splash_full()
		//	pgx_lcd_hd44780_splash_slide()
		//	pgx_lcd_hd44780_read_byte()
		//	pgx_lcd_hd44780_char_generator_from_EE()
		//	pgx_lcd_hd44780_write_p_float()
		
		//------------------------------------------------------------------------------------------------------------
		//		COMPULSORY FUNCTIONS ( must be compiled ):
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	pgx_lcd_hd44780_init()
		//	pgx_lcd_hd44780_init_routine()
		//	pgx_lcd_hd44780_wait_busy()
		//	pgx_ldc_hd44780_write_nibble()
		//	pgx_lcd_hd44780_write_byte()
		//	pgx_lcd_hd44780_en_select()
		//	pgx_lcd_hd44780_clear()
		//	pgx_lcd_hd44780_goto()
		//	pgx_lcd_hd44780_put_char()
		//	pgx_lcd_hd44780_write_string()
	#endif

	
	//==============================================================================
	//		RTC_DS1302  -  S e l e c t i v e   c o m p i l i n g
	//==============================================================================
	#if ( PGIMX_RTC_DS1302 == PGX_ENABLE )
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( manual )
		//------------------------------------------------------------------------------------------------------------
		//pgx_rtc_ds1302_use_min()
		#define	PGX_RTC_DS1302_USE_MIN							PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_rtc_ds1302_use_hour()
		#define	PGX_RTC_DS1302_USE_HOUR							PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_rtc_ds1302_use_day()
		#define	PGX_RTC_DS1302_USE_DAY							PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_rtc_ds1302_use_month()
		#define	PGX_RTC_DS1302_USE_MONTH							PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_rtc_ds1302_use_year()
		#define	PGX_RTC_DS1302_USE_YEAR							PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_rtc_ds1302_use_weekday()
		#define	PGX_RTC_DS1302_USE_WEEKDAY						PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE

		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( semi-automatic )
		//------------------------------------------------------------------------------------------------------------
		//pgx_rtc_ds1302_wr_time_all()
		#define	PGX_RTC_DS1302_WR_TIME_ALL						PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_rtc_ds1302_rd_time_all()
		#define	PGX_RTC_DS1302_RD_TIME_ALL						PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_rtc_ds1302_wr_date_all()
		#define	PGX_RTC_DS1302_WR_DATE_ALL						PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_rtc_ds1302_rd_date_all()
		#define	PGX_RTC_DS1302_RD_DATE_ALL						PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS ARE AUTOMATICALLY DISABLED IF NOT REQUIRED:
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	None.

		//------------------------------------------------------------------------------------------------------------
		//		COMPULSORY FUNCTIONS ( must be compiled ):
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	pgx_rtc_ds1302_init()
		//	pgx_rtc_ds1302_wr_access()
		//	pgx_rtc_ds1302_start()
		//	pgx_rtc_ds1302_stop()
		//	pgx_rtc_ds1302_wr_time_sec()
		//	pgx_rtc_ds1302_rd_time_sec()
	#endif

	
	//==============================================================================
	//		AD_CONVERTER  -  S e l e c t i v e   c o m p i l i n g
	//==============================================================================
	#if ( PGIMX_AD_CONVERTER == PGX_ENABLE )
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( manual )
		//------------------------------------------------------------------------------------------------------------
		//pgx_adc_get_user_scale()
		#define	PGX_ADC_GET_USER_SCALE							PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_adc_start_avg()
		#define	PGX_ADC_START_AVG								PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_adc_get_perc()
		#define	PGX_ADC_GET_PERC									PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_adc_get_perc_f()
		#define	PGX_ADC_GET_PERC_F								PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( semi-automatic )
		//------------------------------------------------------------------------------------------------------------
		//	None.
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS ARE AUTOMATICALLY DISABLED IF NOT REQUIRED:
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	None.
		
		//------------------------------------------------------------------------------------------------------------
		//		COMPULSORY FUNCTIONS ( must be compiled ):
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	pgx_adc_init()
		//	pgx_adc_set()
		//	pgx_adc_start()
		//	pgx_adc_get()
	#endif
	
	
	//==============================================================================
	//		CALDELAY  -  S e l e c t i v e   c o m p i l i n g
	//==============================================================================
	#if ( PGIMX_CAL_DELAY == PGX_ENABLE )
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( manual )
		//------------------------------------------------------------------------------------------------------------
		//pgx_delay_sec()
		#define	PGX_DELAY_SEC									PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_delay_msec()
		#define	PGX_DELAY_MSEC									PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_delay_usec()
		#define	PGX_DELAY_USEC									PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_delay()
		#define	PGX_DELAY										PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( semi-automatic )
		//------------------------------------------------------------------------------------------------------------
		//pgx_delay_high_priority()
		#define	PGX_DELAY_HIGH_PRIORITY							PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS ARE AUTOMATICALLY DISABLED IF NOT REQUIRED:
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	None.
		
		//------------------------------------------------------------------------------------------------------------
		//		COMPULSORY FUNCTIONS ( must be compiled ):
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	pgx_delay_NinstusCalc()
	#endif
	
	
	//==============================================================================
	//		EE  -  S e l e c t i v e   c o m p i l i n g
	//==============================================================================
	#if ( PGIMX_EE == PGX_ENABLE )
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( manual )
		//------------------------------------------------------------------------------------------------------------
		//pgx_ee_write()
		#define	PGX_EE_WRITE										PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_ee_read()
		#define	PGX_EE_READ										PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_ee_write_buffer()
		#define	PGX_EE_WRITE_BUFFER								PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_ee_read_buffer()
		#define	PGX_EE_READ_BUFFER								PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( semi-automatic )
		//------------------------------------------------------------------------------------------------------------
		//	None.
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS ARE AUTOMATICALLY DISABLED IF NOT REQUIRED:
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	None.
		
		//------------------------------------------------------------------------------------------------------------
		//		COMPULSORY FUNCTIONS ( must be compiled ):
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	pgx_ee_init()
	#endif


	//==============================================================================
	//		PWM  -  S e l e c t i v e   c o m p i l i n g
	//==============================================================================
	#if ( PGIMX_PWM == PGX_ENABLE )
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( manual )
		//------------------------------------------------------------------------------------------------------------
		//pgx_pwm_stop()
		#define	PGX_PWM_STOP										PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_pwm_restart()
		#define	PGX_PWM_RESTART									PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_pwm_shutdown()
		#define	PGX_PWM_SHUTDOWN									PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//pgx_pwm_dc_res_max()
		#define	PGX_PWM_DC_RES_MAX								PGX_INCLUDE	//!< Must be: PGX_INCLUDE || PGX_EXCLUDE
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS CAN BE DISABLED IF NOT USED ( semi-automatic )
		//------------------------------------------------------------------------------------------------------------
		//	None.
		
		//------------------------------------------------------------------------------------------------------------
		//		THESE FUNCTIONS ARE AUTOMATICALLY DISABLED IF NOT REQUIRED:
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	None.
		
		//------------------------------------------------------------------------------------------------------------
		//		COMPULSORY FUNCTIONS ( must be compiled ):
		//		Nothing can be configured here.
		//------------------------------------------------------------------------------------------------------------
		//	pgx_pwm_init()
		//	pgx_pwm_set()
		//	pgx_pwm_dutycycle()
		//	pgx_pwm_start()
	#endif
#endif /* _PGIMX_SELECTIVE_COMPILING_H_ */


