/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_rtc_da1302.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_rtc_da1302.c
							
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

/*!		\file		pgx_rtc_ds1302.h
		\version	0.6-0
		\date		2002 - 2016
		\brief		Support for DS1302 - Real-Time Clock/Calendar Trickle Charge Timekeeping
		\details	
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
*/

//Doc. Ref.: DALLAS Semiconductor (R), DS1302 Trickle-Charge Timekeeping Chip

#ifndef _PGIMX_RTC_DS1302_H_
	#define _PGIMX_RTC_DS1302_H_
	
	#if	( PGIMX_RTC_DS1302 == PGX_ENABLE )
		
		//---[ Delays ]---
		#define	PGX_RTC_DS1302_CS_DELAY	pgx_delay( 10, PGX_USEC );
		//---[ END Delays ]---
		
		//---[ Write Command Addresses ]---
		#define	PGX_RTC_DS1302_CMD_WR_SEC				0x80		//!< Command to set second
		#if( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_WR_MIN			0x82		//!< Command to set minute
		#endif
		#if( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_WR_HOUR			0x84		//!< Command to set hour
		#endif
		#if( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_WR_DAY			0x86		//!< Command to set day
		#endif
		#if( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_WR_MONTH			0x88		//!< Command to set month
		#endif
		#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_WR_WEEKDAY		0x8A		//!< Command to set week day number
		#endif
		#if( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_WR_YEAR			0x8C		//!< Command to set year
		#endif
		#define	PGX_RTC_DS1302_CMD_WR_WRPROTECT			0x8E		//!< Command to set or remove device write protection
//		#define	PGX_RTC_DS1302_CMD_WR_CHARGE				0x90		//!< Command to set trickle-charge configuration (Not yet implemented)
		//---[ END Write Command Addresses ]---
		
		//---[ Read Command Addresses ]---
		#define	PGX_RTC_DS1302_CMD_RD_SEC				0x81		//!< Command to get second
		#if( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_RD_MIN			0x83		//!< Command to get minute
		#endif
		#if( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_RD_HOUR			0x85		//!< Command to get hour
		#endif
		#if( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_RD_DAY			0x87		//!< Command to get day
		#endif
		#if( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_RD_MONTH			0x89		//!< Command to get month
		#endif
		#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_RD_WEEKDAY		0x8B		//!< Command to get week day number
		#endif
		#if( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_CMD_RD_YEAR			0x8D		//!< Command to get year
		#endif
		#define	PGX_RTC_DS1302_CMD_RD_WRPROTECT			0x8F		//!< Command to get device write protection status
//		#define	PGX_RTC_DS1302_CMD_RD_CHARGE				0x91		//!< Command to get trickle-charge configuration (Not yet implemented)
		//---[ END Read Command Addresses ]---
		
		//---[ Error ]---
		#define	PGX_RTC_DS1302_ERROR_VALUE_SEC			201			//!< Wrong seconds value
		#if( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_ERROR_VALUE_MIN		202			//!< Wrong seconds value
		#endif
		#if( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_ERROR_VALUE_HOUR		203			//!< Wrong seconds value
		#endif
		#if( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_ERROR_VALUE_DAY		204			//!< Wrong seconds value
		#endif
		#if( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_ERROR_VALUE_MONTH		205			//!< Wrong seconds value
		#endif
		#if( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_ERROR_VALUE_YEAR		206			//!< Wrong seconds value
		#endif
		#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
			#define	PGX_RTC_DS1302_ERROR_VALUE_WEEKDAY	207			//!< Wrong seconds value
		#endif
		//---[ END Error ]---
		
		//---[ Days of the week ]---
		#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
			enum	_pgx_rtc_ds1302_weekday_ita_enum {
						PGX_RTC_DS1302_WEEKDAY_LUN = 1,
						PGX_RTC_DS1302_WEEKDAY_MAR,
						PGX_RTC_DS1302_WEEKDAY_MER,
						PGX_RTC_DS1302_WEEKDAY_GIO,
						PGX_RTC_DS1302_WEEKDAY_VEN,
						PGX_RTC_DS1302_WEEKDAY_SAB,
						PGX_RTC_DS1302_WEEKDAY_DOM
			};

			enum	_pgx_rtc_ds1302_weekday_eng_enum {
						PGX_RTC_DS1302_WEEKDAY_MON = 1,
						PGX_RTC_DS1302_WEEKDAY_TUE,
						PGX_RTC_DS1302_WEEKDAY_WED,
						PGX_RTC_DS1302_WEEKDAY_THU,
						PGX_RTC_DS1302_WEEKDAY_FRI,
						PGX_RTC_DS1302_WEEKDAY_SAT,
						PGX_RTC_DS1302_WEEKDAY_SUN
			};
		#endif
		//---[ END Days of the week ]---
		
		extern	_pgx_Uint8 	ds1302_sec;						//!<	0-59	( Decimal value accepted range )
		
		#if( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE )
			extern	_pgx_Uint8 	ds1302_min;					//!<	0-59	( Decimal value accepted range )
		#endif
		#if( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE )
			extern	_pgx_Uint8 	ds1302_hour;				//!<	0-23	( Decimal value accepted range )
		#endif
		#if( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE )
			extern	_pgx_Uint8 	ds1302_day;					//!<	1-31	( Decimal value accepted range )
		#endif
		#if( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE )
			extern	_pgx_Uint8 	ds1302_month;				//!<	1-12	( Decimal value accepted range )
		#endif
		#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
			extern	_pgx_Uint8 	ds1302_weekday;				//!<	1-7		( Decimal value accepted range )
		#endif
		#if( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE )
			extern	_pgx_Uint8 	ds1302_year;				//!<	00-99	( Decimal value accepted range )
		#endif
		
		extern	_pgx_Uint8 	ds1302_halt_clock;				//!<	Return or set clock flag status ( 1 = stopped; 0 = running )
		
		/*!
			\brief	Initializes the DS1302 clock module.
		*/
		void		pgx_rtc_ds1302_init( void );
		
		/*!
			\brief	Enables or disables write access to the DS1302 registers.
			\param	ds1302_wr_access: PGX_ENABLE to allow writes, PGX_DISABLE to protect them.
		*/
		void		pgx_rtc_ds1302_wr_access( _pgx_Uint8 ds1302_wr_access );
		
		/*!
			\brief	Starts the clock (clears the clock halt flag).
		*/
		void		pgx_rtc_ds1302_start( void );
		
		/*!
			\brief	Stops the clock (sets the clock halt flag).
		*/
		void		pgx_rtc_ds1302_stop( void );
		
		_pgx_Uint8	pgx_rtc_ds1302_wr_time_sec( _pgx_Uint8 ds1302_set_sec );
		
		#if( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE )
			/*!
				\brief	Writes the minutes to the DS1302 after checking its range.
				\return	PGX_OK on success, PGX_NOK if the value is out of range.
				\param	ds1302_set_min: minutes to write, in decimal (0-59).
			*/
			_pgx_Uint8	pgx_rtc_ds1302_wr_time_min( _pgx_Uint8 ds1302_set_min );
		#endif
		#if( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE )
			/*!
				\brief	Writes the hours to the DS1302 after checking its range.
				\return	PGX_OK on success, PGX_NOK if the value is out of range.
				\param	ds1302_set_hour: hours to write, in decimal (0-23).
			*/
			_pgx_Uint8	pgx_rtc_ds1302_wr_time_hour( _pgx_Uint8 ds1302_set_hour );	
		#endif
		#if( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE )
			/*!
				\brief	Writes the day of the month to the DS1302 after checking its range.
				\return	PGX_OK on success, PGX_NOK if the value is out of range.
				\param	ds1302_set_day: day of the month to write, in decimal (1-31).
			*/
			_pgx_Uint8	pgx_rtc_ds1302_wr_date_day( _pgx_Uint8 ds1302_set_day );
		#endif
		#if( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE )
			/*!
				\brief	Writes the month to the DS1302 after checking its range.
				\return	PGX_OK on success, PGX_NOK if the value is out of range.
				\param	ds1302_set_month: month to write, in decimal (1-12).
			*/
			_pgx_Uint8	pgx_rtc_ds1302_wr_date_month( _pgx_Uint8 ds1302_set_month );
		#endif
		#if( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE )
			/*!
				\brief	Writes the year to the DS1302 after checking its range.
				\return	PGX_OK on success, PGX_NOK if the value is out of range.
				\param	ds1302_set_year: year to write, in decimal (0-99).
			*/
			_pgx_Uint8	pgx_rtc_ds1302_wr_date_year( _pgx_Uint8 ds1302_set_year );
		#endif
		#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
			/*!
				\brief	Writes the day of the week to the DS1302 after checking its range.
				\return	PGX_OK on success, PGX_NOK if the value is out of range.
				\param	ds1302_set_weekday: day of the week to write, in decimal (1-7).
			*/
			_pgx_Uint8	pgx_rtc_ds1302_wr_weekday( _pgx_Uint8 ds1302_set_weekday );
		#endif
		
		#if( PGX_RTC_DS1302_WR_TIME_ALL == PGX_INCLUDE )
			#if( ( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE ) )
				/*!
					\brief	Writes hours, minutes and seconds to the DS1302.
					\param	ds1302_set_hour_all: hours (0-23); ds1302_set_min_all: minutes (0-59); ds1302_set_sec_all: seconds (0-59).
				*/
			void	pgx_rtc_ds1302_wr_time_all( _pgx_Uint8 ds1302_set_hour_all, _pgx_Uint8 ds1302_set_min_all, _pgx_Uint8 ds1302_set_sec_all );
			#endif
		#endif		
		#if( PGX_RTC_DS1302_WR_DATE_ALL == PGX_INCLUDE )
			#if( ( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_MONTH  == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_YEAR  == PGX_INCLUDE ) )
				/*!
					\brief	Writes day, month and year to the DS1302.
					\param	ds1302_set_day_all: day (1-31); ds1302_set_month_all: month (1-12); ds1302_set_year_all: year (0-99).
				*/
			void	pgx_rtc_ds1302_wr_date_all( _pgx_Uint8 ds1302_set_day_all, _pgx_Uint8 ds1302_set_month_all, _pgx_Uint8 ds1302_set_year_all );
			#endif
		#endif
		
		void	pgx_rtc_ds1302_rd_time_sec( void );
		#if( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE )
			/*!
				\brief	Reads the minutes from the DS1302 into the global variable ds1302_min.
			*/
			void	pgx_rtc_ds1302_rd_time_min( void );
		#endif
		#if( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE )
			/*!
				\brief	Reads the hours from the DS1302 into the global variable ds1302_hour.
			*/
			void	pgx_rtc_ds1302_rd_time_hour( void );
		#endif
		#if( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE )
			/*!
				\brief	Reads the day of the month from the DS1302 into the global variable ds1302_day.
			*/
			void	pgx_rtc_ds1302_rd_date_day( void );
		#endif
		#if( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE )
			/*!
				\brief	Reads the month from the DS1302 into the global variable ds1302_month.
			*/
			void	pgx_rtc_ds1302_rd_date_month( void );
		#endif
		#if( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE )
			/*!
				\brief	Reads the year from the DS1302 into the global variable ds1302_year.
			*/
			void	pgx_rtc_ds1302_rd_date_year( void );
		#endif
		#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
			/*!
				\brief	Reads the day of the week from the DS1302 into the global variable ds1302_weekday.
			*/
			void	pgx_rtc_ds1302_rd_weekday( void );
		#endif
		
		#if( PGX_RTC_DS1302_RD_TIME_ALL == PGX_INCLUDE )
			#if( ( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE ) )		
				/*!
					\brief	Reads hours, minutes and seconds into ds1302_hour, ds1302_min and ds1302_sec.
				*/
				void	pgx_rtc_ds1302_rd_time_all( void );
			#endif
		#endif
		#if( PGX_RTC_DS1302_RD_DATE_ALL == PGX_INCLUDE )
			#if( ( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE ) )
				/*!
					\brief	Reads day, month and year into ds1302_day, ds1302_month and ds1302_year.
				*/
				void	pgx_rtc_ds1302_rd_date_all( void );
			#endif
		#endif
		
	#endif
#endif	/* _PGIMX_RTC_DS1302_H_ */


