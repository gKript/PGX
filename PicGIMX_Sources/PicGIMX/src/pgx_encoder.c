/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_encoder.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_encoder.h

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
		\file		pgx_encoder.c
		\version	0.5-0
		\date		2002 - 2015
		\brief		To drive a Gk encoder.
		\author		Danilo Zannoni (AsYntote)
		\author		Corrado Tumiati (SkyMatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/


#include "pgx.h"

#if ( PGIMX_ENCODER == PGX_ENABLE )

	#if ( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif

	_pgx_int8 pgx_encoder_button;
	_pgx_int8 pgx_encoder_direction;
//	_pgx_int8 pgx_encoder_intensity = 0;


	void pgx_encoder_init( void ) {
		PGX_ENCODER_STEP_TRIS = PGX_IN;
		PGX_ENCODER_DIR_TRIS = PGX_IN;
		PGX_ENCODER_SW_TRIS = PGX_IN;
		pgx_encoder_button = PGX_NO;
		pgx_encoder_direction = PGX_ENCODER_UNK;
	}


	_pgx_int8	pgx_encoder_get_direction( void ) {
		pgx_encoder_direction = 	PGX_ENCODER_DIR;
	}


	void pgx_encoder_start_end_pulse_block( ) {
		while( ! PGX_ENCODER_STEP );
		pgx_delay_msec( DELAY_AR );
		while( PGX_ENCODER_STEP );
	}


	_pgx_Uint8 pgx_encoder_start_end_pulse_non_block( ) {
		if ( PGX_ENCODER_STEP ) {
			pgx_delay_msec( DELAY_AR );
			while( PGX_ENCODER_STEP );
			return PGX_ENCODER_EVENT_OCCURRED;
		}
		return PGX_NONE;
	}


	/*
	if ( pgx_encoder_button == PGX_YES )	pulsante premuto
	if ( pgx_encoder_intensity > 0 )	encoder girato di "pgx_encoder_intensity" step e "pgx_encoder_direction" direzione
	ENC_CW;ENC_CCW; [GLOBALI]=> pgx_encoder_direction; pgx_encoder_intensity;
	*/
	_pgx_int8	pgx_encoder_pulse( void ) {
//		_pgx_Uint16 t = 0 , vel = 0;
//		_pgx_int8 res = 0;
		pgx_encoder_button = PGX_NO;
		pgx_encoder_direction = PGX_ENCODER_UNK;
		pgx_delay_msec( DELAY_AR );
		while ( ! PGX_ENCODER_STEP ) {
			if( PGX_ENCODER_SW ) {
				pgx_encoder_button = PGX_YES;
				return PGX_ENCODER_PRESSED;
			}
		}
		pgx_delay_msec( DELAY_AR );
		pgx_encoder_direction = PGX_ENCODER_DIR;
//		#if ( PGX_ENCODER_INTENSITY == PGX_ENABLE )
//			for ( t = 0 ; t < ITERATION ; t++ ) {
//				if ( enc_start_end_pulse_non_block( ) )
//					vel++;
//			}
//			if ( vel <= ENC_DELAY_2 )
//				res = 1;
//			if ( vel > ENC_DELAY_2 )
//				res = 2;
//			if ( vel > ENC_DELAY_3 )
//				res = 3;
//			if ( vel > ENC_DELAY_4 )
//				if ( vel > ENC_DELAY_4 )
//					res = 4;
//			pgx_encoder_intensity = res;
//			return( res );
//		#else
//			pgx_encoder_intensity = PGX_YES;
			return( pgx_encoder_direction );
//		#endif
	}
#endif


