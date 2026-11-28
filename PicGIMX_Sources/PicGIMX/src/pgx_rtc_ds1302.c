/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_rtc_da1302.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_rtc_da1302.h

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

/*!		\file		pgx_rtc_ds1302.c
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

#include "pgx.h"

#if ( PGIMX_RTC_DS1302 == PGX_ENABLE )

	#if ( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif
	
	//Doc. Ref.: DALLAS Semiconductor (R), DS1302 Trickle-Charge Timekeeping Chip
	
	_pgx_Uint8 ds1302_sec;				//	0-59
	#if( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE )
		_pgx_Uint8 ds1302_min;			//	0-59
	#endif
	#if( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE )
		_pgx_Uint8 ds1302_hour;			//	0-23
	#endif
	#if( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE )
		_pgx_Uint8 ds1302_day;			//	1-31
	#endif
	#if( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE )
		_pgx_Uint8 ds1302_month;			//	1-12
	#endif
	#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
		_pgx_Uint8 ds1302_weekday;		//	1-7
	#endif
	#if( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE )
		_pgx_Uint8 ds1302_year;			//	00-99
	#endif
	_pgx_Uint8 ds1302_halt_clock;		//	( 1 = stopped; 0 = running )
	
	
	void	pgx_rtc_ds1302_init( void ) {
		PGX_RTC_DS1302_CS 		= PGX_DISABLE;
		PGX_RTC_DS1302_CS_TRIS 	= PGX_OUT;

			ds1302_sec			= 0x00;	//Required for start and stop function too
		#if( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE )
			ds1302_min			= 0x00;
		#endif
		#if( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE )
			ds1302_hour			= 0x00;
		#endif
		#if( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE )
			ds1302_day			= 0x00;
		#endif
		#if( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE )
			ds1302_month		= 0x00;
		#endif
		#if( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE )
			ds1302_year			= 0x00;
		#endif
		#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
			ds1302_weekday		= 0x00;
		#endif

		ds1302_halt_clock	= 0x00; //Running clock	( At power on, the relative bit is NOT defined! )
		pgx_rtc_ds1302_wr_access( PGX_DISABLE ); //Protect stored information ( At power on, the relative bit is NOT defined! )
	}

	
	void	pgx_rtc_ds1302_wr_access( _pgx_Uint8 ds1302_wr_access ) { //PGX_ENABLE, PGX_DISABLE
		PGX_RTC_DS1302_CS = PGX_ENABLE;
		PGX_RTC_DS1302_CS_DELAY
		pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_WR_WRPROTECT ); //Command to write WP ( Write Protect ) Bit7 ( 1 = Protected )
		if( ds1302_wr_access )
			pgx_3wire_wr_byte( 0b00000000 ); //Bit7 = 0 to enable writing
		else
			pgx_3wire_wr_byte( 0b10000000 ); //Bit7 = 1 to disable writing
		PGX_RTC_DS1302_CS = PGX_DISABLE;
		PGX_RTC_DS1302_CS_DELAY
	}
	
	
	void	pgx_rtc_ds1302_start( void ) {
		//---[ Start clock ]--------------------------------------------------
		pgx_rtc_ds1302_rd_time_sec( );
		ds1302_halt_clock = 0x00;
		pgx_rtc_ds1302_wr_time_sec( ds1302_sec );
	}
	
	
	void	pgx_rtc_ds1302_stop( void ) {
		//---[ Stop clock ]---------------------------------------------------
		pgx_rtc_ds1302_rd_time_sec( );
		ds1302_halt_clock = 0x01;
		pgx_rtc_ds1302_wr_time_sec( ds1302_sec );
	}


	_pgx_Uint8	pgx_rtc_ds1302_wr_time_sec( _pgx_Uint8 ds1302_set_sec ) {	//Required for start and stop function too
		//---[ Write SECOND ]-------------------------------------------------
		_pgx_Uint8 temp;
		pgx_rtc_ds1302_wr_access( PGX_ENABLE );
		if( ds1302_set_sec < 60 ) {	//0-59; unsigned, never is < 0.
			temp = 0x00;
			temp = ( ( ( ds1302_set_sec / 10 ) << 4 ) + ( ds1302_set_sec % 10 ) );
			if( ds1302_halt_clock )
				temp = temp | 0b10000000; //Set "Clock Halt Flag" bit7 high to stop clock and go in low power mode!
			PGX_RTC_DS1302_CS = PGX_ENABLE;
			PGX_RTC_DS1302_CS_DELAY
			pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_WR_SEC ); //Command to write seconds
			pgx_3wire_wr_byte( temp );
			PGX_RTC_DS1302_CS = PGX_DISABLE;
			PGX_RTC_DS1302_CS_DELAY
		}
		else {
			#if( PGX_ERROR_IS_ENABLE == PGX_ENABLE )	//Error: wrong second value;
				pgx_error_set( PGX_ERROR_RTC_DS1302 , PGX_RTC_DS1302_ERROR_VALUE_SEC , PGX_ERROR_ERROR );
			#endif
			return PGX_NOK;
		}
		pgx_rtc_ds1302_wr_access( PGX_DISABLE );
		return PGX_OK;
	}
	
	
	#if( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE )
		_pgx_Uint8	pgx_rtc_ds1302_wr_time_min( _pgx_Uint8 ds1302_set_min ) {		
			//---[ Write MINUTE ]-------------------------------------------------
			_pgx_Uint8 temp;
			pgx_rtc_ds1302_wr_access( PGX_ENABLE );
			if( ds1302_set_min < 60 ) {	//0-59; unsigned, never is < 0.
				temp = 0x00;
				temp = ( ( ( ds1302_set_min / 10 ) << 4 ) + ( ds1302_set_min % 10 ) );
				PGX_RTC_DS1302_CS = PGX_ENABLE;
				PGX_RTC_DS1302_CS_DELAY
				pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_WR_MIN ); //Command to write minutes
				pgx_3wire_wr_byte( temp );
				PGX_RTC_DS1302_CS = PGX_DISABLE;
				PGX_RTC_DS1302_CS_DELAY
			}
			else {
				#if( PGX_ERROR_IS_ENABLE == PGX_ENABLE )	//Error: wrong minute value;
					pgx_error_set( PGX_ERROR_RTC_DS1302 , PGX_RTC_DS1302_ERROR_VALUE_MIN , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
			pgx_rtc_ds1302_wr_access( PGX_DISABLE );
			return PGX_OK;
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE )
		_pgx_Uint8	pgx_rtc_ds1302_wr_time_hour( _pgx_Uint8 ds1302_set_hour ) {	
			//---[ Write HOUR ]---------------------------------------------------
			_pgx_Uint8 temp;
			pgx_rtc_ds1302_wr_access( PGX_ENABLE );
			if( ds1302_set_hour < 24 ) { //0-23; unsigned, never is < 0.
				temp = 0x00;
				temp = ( ( ( ds1302_set_hour / 10 ) << 4 ) + ( ds1302_set_hour % 10 ) );
				PGX_RTC_DS1302_CS = PGX_ENABLE;
				PGX_RTC_DS1302_CS_DELAY
				pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_WR_HOUR ); //Command to write hours
				pgx_3wire_wr_byte( temp );
				PGX_RTC_DS1302_CS = PGX_DISABLE;
				PGX_RTC_DS1302_CS_DELAY
			}
			else {
				#if( PGX_ERROR_IS_ENABLE == PGX_ENABLE )	//Error: wrong hour value;
					pgx_error_set( PGX_ERROR_RTC_DS1302 , PGX_RTC_DS1302_ERROR_VALUE_HOUR , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
			pgx_rtc_ds1302_wr_access( PGX_DISABLE );
			return PGX_OK;
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE )
		_pgx_Uint8	pgx_rtc_ds1302_wr_date_day( _pgx_Uint8 ds1302_set_day ) {
			//---[ Write DAY (1-31) ]---------------------------------------------
			_pgx_Uint8 temp;
			pgx_rtc_ds1302_wr_access( PGX_ENABLE );
			if( ( ds1302_set_day > 0 ) &&  ( ds1302_set_day < 32 ) ) { //1-31
				temp = 0x00;
				temp = ( ( ( ds1302_set_day / 10 ) << 4 ) + ( ds1302_set_day % 10 ) );
				PGX_RTC_DS1302_CS = PGX_ENABLE;
				PGX_RTC_DS1302_CS_DELAY
				pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_WR_DAY ); //Command to write day
				pgx_3wire_wr_byte( temp );
				PGX_RTC_DS1302_CS = PGX_DISABLE;
				PGX_RTC_DS1302_CS_DELAY
			}
			else {
				#if( PGX_ERROR_IS_ENABLE == PGX_ENABLE )	//Error: wrong day value;
					pgx_error_set( PGX_ERROR_RTC_DS1302 , PGX_RTC_DS1302_ERROR_VALUE_DAY , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
			pgx_rtc_ds1302_wr_access( PGX_DISABLE );
			return PGX_OK;
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE )
		_pgx_Uint8	pgx_rtc_ds1302_wr_date_month( _pgx_Uint8 ds1302_set_month ) {
			//---[ Write MONTH ]--------------------------------------------------
			_pgx_Uint8 temp;
			pgx_rtc_ds1302_wr_access( PGX_ENABLE );
			if( ( ds1302_set_month > 0 ) &&  ( ds1302_set_month < 13 ) ) { //1-12
				temp = 0x00;
				temp = ( ( ( ds1302_set_month / 10 ) << 4 ) + ( ds1302_set_month % 10 ) );
				PGX_RTC_DS1302_CS = PGX_ENABLE;
				PGX_RTC_DS1302_CS_DELAY
				pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_WR_MONTH ); //Command to write month
				pgx_3wire_wr_byte( temp );
				PGX_RTC_DS1302_CS = PGX_DISABLE;
				PGX_RTC_DS1302_CS_DELAY
			}
			else {
				#if( PGX_ERROR_IS_ENABLE == PGX_ENABLE )	//Error: wrong month value;
					pgx_error_set( PGX_ERROR_RTC_DS1302 , PGX_RTC_DS1302_ERROR_VALUE_MONTH , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
			pgx_rtc_ds1302_wr_access( PGX_DISABLE );
			return PGX_OK;
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE )
		_pgx_Uint8	pgx_rtc_ds1302_wr_date_year( _pgx_Uint8 ds1302_set_year ) {
			//---[ Write YEAR ]---------------------------------------------------
			_pgx_Uint8 temp;
			pgx_rtc_ds1302_wr_access( PGX_ENABLE );
			if( ( ds1302_set_year > 0 ) &&  ( ds1302_set_year < 100 ) ) { //00-99
				temp = 0x00;
				temp = ( ( ( ds1302_set_year / 10 ) << 4 ) + ( ds1302_set_year % 10 ) );
				PGX_RTC_DS1302_CS = PGX_ENABLE;
				PGX_RTC_DS1302_CS_DELAY
				pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_WR_YEAR ); //Command to write year
				pgx_3wire_wr_byte( temp );
				PGX_RTC_DS1302_CS = PGX_DISABLE;
				PGX_RTC_DS1302_CS_DELAY
			}
			else {
				#if( PGX_ERROR_IS_ENABLE == PGX_ENABLE )	//Error: wrong year value;
					pgx_error_set( PGX_ERROR_RTC_DS1302 , PGX_RTC_DS1302_ERROR_VALUE_YEAR , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
			pgx_rtc_ds1302_wr_access( PGX_DISABLE );
			return PGX_OK;
		}
	#endif

	
	#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
		_pgx_Uint8	pgx_rtc_ds1302_wr_weekday( _pgx_Uint8 ds1302_set_weekday ) {
			//---[ Write WEEKDAY (1-7) ]------------------------------------------
			_pgx_Uint8 temp;
			pgx_rtc_ds1302_wr_access( PGX_ENABLE );
			if( ( ds1302_set_weekday > 0 ) &&  ( ds1302_set_weekday < 8 ) ) { //1-7
				PGX_RTC_DS1302_CS = PGX_ENABLE;
				PGX_RTC_DS1302_CS_DELAY
				pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_WR_WEEKDAY ); //Command to write weekday
				pgx_3wire_wr_byte( ds1302_set_weekday );
				PGX_RTC_DS1302_CS = PGX_DISABLE;
				PGX_RTC_DS1302_CS_DELAY
			}
			else {
				#if( PGX_ERROR_IS_ENABLE == PGX_ENABLE )	//Error: wrong day of the week value;
					pgx_error_set( PGX_ERROR_RTC_DS1302 , PGX_RTC_DS1302_ERROR_VALUE_WEEKDAY , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
			pgx_rtc_ds1302_wr_access( PGX_DISABLE );
			return PGX_OK;
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_WR_TIME_ALL == PGX_INCLUDE )
		#if( ( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE ) )
			void	pgx_rtc_ds1302_wr_time_all( _pgx_Uint8 ds1302_set_hour_all, _pgx_Uint8 ds1302_set_min_all, _pgx_Uint8 ds1302_set_sec_all ) {
				//---[ Write TIME ALL ]-----------------------------------------------
				pgx_rtc_ds1302_wr_time_hour( ds1302_set_hour_all );
				pgx_rtc_ds1302_wr_time_min( ds1302_set_min_all );
				pgx_rtc_ds1302_wr_time_sec( ds1302_set_sec_all );
			}
		#endif
	#endif
	
	
	#if( PGX_RTC_DS1302_WR_DATE_ALL == PGX_INCLUDE )
		#if( ( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_MONTH  == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_YEAR  == PGX_INCLUDE ) )
			void	pgx_rtc_ds1302_wr_date_all( _pgx_Uint8 ds1302_set_day_all, _pgx_Uint8 ds1302_set_month_all, _pgx_Uint8 ds1302_set_year_all ) {
				//---[ Write DATE ALL ]-----------------------------------------------
				pgx_rtc_ds1302_wr_date_day( ds1302_set_day_all );
				pgx_rtc_ds1302_wr_date_month(  ds1302_set_month_all );
				pgx_rtc_ds1302_wr_date_year( ds1302_set_year_all );
			}
		#endif
	#endif
	

	void	pgx_rtc_ds1302_rd_time_sec( void ) {	//Required for start and stop function too
		//---[ Read SECOND ]--------------------------------------------------
		_pgx_Uint8 temp;
		PGX_RTC_DS1302_CS = PGX_ENABLE;
		PGX_RTC_DS1302_CS_DELAY
		pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_RD_SEC ); //Command to read "Clock Halt Flag" and seconds
		temp = pgx_3wire_rd_byte( );
		ds1302_halt_clock = temp & 0b10000000; //1 = stopped
		temp = temp & 0b01111111; //Clear "Clock Halt Flag" bit to extract right seconds
		ds1302_sec = ( ( temp >> 4 ) * 10 ) + ( temp & 0b00001111 );
		PGX_RTC_DS1302_CS = PGX_DISABLE;
		PGX_RTC_DS1302_CS_DELAY
	}

	
	#if( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE )
		void	pgx_rtc_ds1302_rd_time_min( void ) {
			//---[ Read MINUTE ]--------------------------------------------------
			_pgx_Uint8 temp;
			PGX_RTC_DS1302_CS = PGX_ENABLE;
			PGX_RTC_DS1302_CS_DELAY
			pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_RD_MIN ); //Command to read minutes
			temp = pgx_3wire_rd_byte( );
			temp = temp & 0b01111111; //Clear unused Bit7
			ds1302_min = ( ( temp >> 4 ) * 10 ) + ( temp & 0b00001111 );
			PGX_RTC_DS1302_CS = PGX_DISABLE;
			PGX_RTC_DS1302_CS_DELAY
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE )
		void	pgx_rtc_ds1302_rd_time_hour( void ) {
			//---[ Read HOUR ]----------------------------------------------------
			_pgx_Uint8 temp;
			PGX_RTC_DS1302_CS = PGX_ENABLE;
			PGX_RTC_DS1302_CS_DELAY
			pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_RD_HOUR ); //Command to read hours
			temp = pgx_3wire_rd_byte( );
			temp = temp & 0b00111111; //Clear unused Bit7 and Bit6, h24 NOT supported!
			ds1302_hour = ( ( temp >> 4 ) * 10 ) + ( temp & 0b00001111 );
			PGX_RTC_DS1302_CS = PGX_DISABLE;
			PGX_RTC_DS1302_CS_DELAY
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE )
		void	pgx_rtc_ds1302_rd_date_day( void ) {
			//---[ Read DAY (1-31) ]----------------------------------------------
			_pgx_Uint8 temp;
			PGX_RTC_DS1302_CS = PGX_ENABLE;
			PGX_RTC_DS1302_CS_DELAY
			pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_RD_DAY ); //Command to read day 1-31
			temp = pgx_3wire_rd_byte( );
			temp = temp & 0b00111111; //Clear unused Bit7 and Bit6
			ds1302_day = ( ( temp >> 4 ) * 10 ) + ( temp & 0b00001111 );
			PGX_RTC_DS1302_CS = PGX_DISABLE;
			PGX_RTC_DS1302_CS_DELAY
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE )
		void	pgx_rtc_ds1302_rd_date_month( void ) {
			//---[ Read MONTH ]---------------------------------------------------
			_pgx_Uint8 temp;
			PGX_RTC_DS1302_CS = PGX_ENABLE;
			PGX_RTC_DS1302_CS_DELAY
			pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_RD_MONTH ); //Command to read month
			temp = pgx_3wire_rd_byte( );
			temp = temp & 0b00011111; //Clear unused Bit7, Bit6 and Bit5
			ds1302_month = ( ( temp >> 4 ) * 10 ) + ( temp & 0b00001111 );
			PGX_RTC_DS1302_CS = PGX_DISABLE;
			PGX_RTC_DS1302_CS_DELAY
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE )
		void	pgx_rtc_ds1302_rd_date_year( void ) {
			//---[ Read YEAR ]----------------------------------------------------
			_pgx_Uint8 temp;
			PGX_RTC_DS1302_CS = PGX_ENABLE;
			PGX_RTC_DS1302_CS_DELAY
			pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_RD_YEAR ); //Command to read year
			temp = pgx_3wire_rd_byte( );
			ds1302_year = ( ( temp >> 4 ) * 10 ) + ( temp & 0b00001111 );
			PGX_RTC_DS1302_CS = PGX_DISABLE;
			PGX_RTC_DS1302_CS_DELAY
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_USE_WEEKDAY == PGX_INCLUDE )
		void	pgx_rtc_ds1302_rd_weekday( void ) {
			//---[ Read WEEKDAY (1-7) ]-------------------------------------------
			_pgx_Uint8 temp;
			PGX_RTC_DS1302_CS = PGX_ENABLE;
			PGX_RTC_DS1302_CS_DELAY
			pgx_3wire_wr_byte( PGX_RTC_DS1302_CMD_RD_WEEKDAY ); //Command to read weekday 1-7
			temp = pgx_3wire_rd_byte( );
			ds1302_weekday = ( temp & 0b00000111 ); //Clear unused Bit7 - Bit3
			PGX_RTC_DS1302_CS = PGX_DISABLE;
			PGX_RTC_DS1302_CS_DELAY
		}
	#endif
	
	
	#if( PGX_RTC_DS1302_RD_TIME_ALL == PGX_INCLUDE )
		#if( ( PGX_RTC_DS1302_USE_MIN == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_HOUR == PGX_INCLUDE ) )
			void	pgx_rtc_ds1302_rd_time_all( void ) {
				//---[ Read TIME ALL ]------------------------------------------------
				pgx_rtc_ds1302_rd_time_sec( );
				pgx_rtc_ds1302_rd_time_min( );
				pgx_rtc_ds1302_rd_time_hour( );
			}
		#endif
	#endif
	
	
	#if( PGX_RTC_DS1302_RD_DATE_ALL == PGX_INCLUDE )
		#if( ( PGX_RTC_DS1302_USE_DAY == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_MONTH == PGX_INCLUDE ) && ( PGX_RTC_DS1302_USE_YEAR == PGX_INCLUDE ) )
			void	pgx_rtc_ds1302_rd_date_all( void ) {
				//---[ Read DATE ALL ]------------------------------------------------
				pgx_rtc_ds1302_rd_date_day( );
				pgx_rtc_ds1302_rd_date_month( );
				pgx_rtc_ds1302_rd_date_year( );
			}
		#endif
	#endif
	
#endif


