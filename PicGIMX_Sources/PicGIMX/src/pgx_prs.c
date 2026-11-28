/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_prs.c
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
		\file		pgx_prs.c
		\version	0.5-0
		\date		2002 - 2017
		\brief		Pseudo Random Sequencer
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This file is defined as public and therefore must be edited for proper configuration of the library.
*/

#include "pgx.h"

#if ( PGIMX_PRS == PGX_ENABLE )

	#if	( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif

	_pgx_Uint32	pgx_prs_twisted	= 0;
	_pgx_Uint32	pgx_prs_seeded	= PGX_PRS_SEED;		//default value
	_pgx_Uint8   pgx_prs_rand		= 0; 

	void pgx_prs_seed( _pgx_Uint32 seed ) {
		if ( seed != 0 )
			pgx_prs_seeded = ( ( ( seed ^ GKGKH32_MASK_XOR ) & GKGKH32_MASK_AND ) | GKGKH32_MASK_OR );
	}

	void pgx_prs_twist( void ) {
		GKTWIST_TWIST( pgx_prs_twisted , GKPRS_MASK_AND_A , GKPRS_MASK_XOR_A , pgx_prs_seeded );
		GKTWIST_TWIST( pgx_prs_twisted , GKPRS_MASK_AND_B , GKPRS_MASK_XOR_B , pgx_prs_seeded );
		GKTWIST_TWIST( pgx_prs_twisted , GKPRS_MASK_AND_C , GKPRS_MASK_XOR_C , pgx_prs_seeded );
		GKTWIST_TWIST( pgx_prs_twisted , GKPRS_MASK_AND_D , GKPRS_MASK_XOR_D , pgx_prs_seeded );
		GKTWIST_TWIST( pgx_prs_twisted , GKPRS_MASK_AND_E , GKPRS_MASK_XOR_E , pgx_prs_seeded );
		GKTWIST_TWIST( pgx_prs_twisted , GKPRS_MASK_AND_F , GKPRS_MASK_XOR_F , pgx_prs_seeded );
	}

	_pgx_Uint8 pgx_prs_rand8( void ) {
		_pgx_Uint8 * t;
		pgx_prs_twist();
		t = (_pgx_Uint8 *)&pgx_prs_twisted;
		pgx_prs_rand = t[ 0 ] + t[ 1 ] + t[ 2 ] + t[ 3 ];
//		printf( "Rand %02X - pgx_prs_twisted %08X - T : %02X - %02X - %02X - %02X\n" , pgx_prs_rand , pgx_prs_twisted , t[3] , t[2] , t[1] , t[0] );
		return pgx_prs_rand;
	}

#endif


