/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_ftoa.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.6
	Current version :		0.6-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_ftoa.h

	START LICENSE	GPL	V3.0

		PicGIMX is a "modular library from scratch".
		PicGIMX is developed to work with PIC18F (R) MCU family only.

		Copyright (C) 2016  gKript.org - We.PIC project - <http://www.gkript.org>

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
		\file		pgx_ftoa.c
		\version	0.6-0
		\date		2002 - 2016
		\brief		To convert a float to string.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#include "pgx.h"

#if ( PGIMX_FTOA == PGX_ENABLE )

	#if ( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> FTOA function >>> Message >>> This file is compiling.
	#endif
	
	char	pgx_ftoa_internal_buffer[ 32 ];
	
	//---[ Ftoa ]-----------------------------------------------------------------------
	char *	pgx_ftoa( _pgx_float pgx_ftoa_value, _pgx_Uint8 pgx_ftoa_trunc_decimal_digits ) {
	//----------------------------------------------------------------------------------
		_pgx_Uint8	index_int_buf = 0;
		_pgx_int8	integer_digits = 1;
		
		if ( pgx_ftoa_value < 0 ) {
			#if ( PGX_FTOA_PRINT_SIGN_MINUS == PGX_YES )
				pgx_ftoa_internal_buffer[ index_int_buf ] = '-';
				index_int_buf++;
			 #endif
			pgx_ftoa_value *= -1;
		}
		else {
			#if ( PGX_FTOA_PRINT_SIGN_PLUS == PGX_YES )
				pgx_ftoa_internal_buffer[ index_int_buf ] = '+';
				index_int_buf++;
			#endif
		}
		while ( pgx_ftoa_value >= 10 ) {
			pgx_ftoa_value = pgx_ftoa_value / 10; //move the decimal point to the left by one digit
			integer_digits++;
		}
		pgx_ftoa_trunc_decimal_digits = pgx_ftoa_trunc_decimal_digits + integer_digits;
		while ( pgx_ftoa_trunc_decimal_digits ) {
			pgx_ftoa_internal_buffer[ index_int_buf ] = (_pgx_Uint8)pgx_ftoa_value + '0'; //print the integer part which is now a single digit
			pgx_ftoa_trunc_decimal_digits--;
			index_int_buf++;
			integer_digits--;
			if ( ( integer_digits == 0 ) && ( pgx_ftoa_trunc_decimal_digits > 0 ) ) { //it avoids printing the '.' with no digit after
				pgx_ftoa_internal_buffer[ index_int_buf ] = '.';
				index_int_buf++;
			}
			pgx_ftoa_value = ( ( pgx_ftoa_value - (_pgx_Uint8)pgx_ftoa_value ) * 10 ); //move the decimal point to the right by one digit and delete the decade
		}
		pgx_ftoa_internal_buffer[ index_int_buf ] = '\0';
		return ( pgx_ftoa_internal_buffer );
	}
	//---[ END Ftoa ]-------------------------------------------------------------------
	
#endif


