//
// pgx_font.h
//
// picGim  -  Generic Information Manager for Pic 18 family uControllers 
// Version 0.5-x
// AsYntote - SkyMatrix
//
/*#############################################################################

	Copyright (C) 2002, 2003 
	Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	This file is part of Gim library.

	picGim is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.

	picGim is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with picGim; if not, write to the Free Software
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

#############################################################################*/

/*!	\file		pgx_font.h
	\version	1.0-0
	\brief		Copyright (C) 2001, 2013<BR>
				Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)<BR>
				Released under the terms of the GNU General Public License v2<BR>
				[ http://gkript.org/gk_gpl_v2.php ]
*/ 		

#ifndef	__PGIMX_FONT_SETUP_H__
	#define	__PGIMX_FONT_SETUP_H__
	
	#if ( PGIMX_FONT == PGX_ENABLE )
		#if	( PGIMX_FONT_5X5_STD == PGX_INCLUDE )
			extern	rom const _pgx_Uint8 pgx_font_5x5_std[];
		#endif
		#if	( PGIMX_FONT_5X5_STD_M == PGX_INCLUDE )
			extern	rom const _pgx_Uint8 pgx_font_5x5_std_m[];
		#endif
		#if	( PGIMX_FONT_5X6_STD == PGX_INCLUDE )
			extern	rom const _pgx_Uint8 pgx_font_5x6_std[];
		#endif
		#if	( PGIMX_FONT_5X6_STD_M == PGX_INCLUDE )
			extern	rom const _pgx_Uint8 pgx_font_5x6_std_m[];
		#endif
		#if	( PGIMX_FONT_5X7_STD == PGX_INCLUDE )
			extern	rom const _pgx_Uint8 pgx_font_5x7_std[];
		#endif
		#if	( PGIMX_FONT_5X7_STD_M == PGX_INCLUDE )
			extern	rom const _pgx_Uint8 pgx_font_5x7_std_m[];
		#endif
	#endif
	
	struct pgx_font_config {
		_pgx_Uint8 width;
		_pgx_Uint8 height;
		_pgx_Uint8 mask;
//		_pgx_Uint8 cur_x;
//		_pgx_Uint8 cur_y;
//		_pgx_Uint8 v_spacing;
//		_pgx_Uint8 h_spacing;
//		_pgx_Uint8 justify_x;
//		_pgx_Uint8 justify_y;
		rom const _pgx_Uint8 *font;
	};
#endif


