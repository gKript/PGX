//
// gim_version.c
//
// PicGim  -  Generic Information Manager for Pic 18 / 24 family uControllers 
// Version 0.5-x
// AsYntote - SkyMatrix
//
/*#############################################################################

	Copyright (C) 2002 - 2014 
	Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	This file is part of PicGim library.

	PicGim is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.

	PicGim is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with picGim; if not, write to the Free Software
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

#############################################################################*/

/*!		\file			gim_version.c
		\version		0.5-0
		\date			2002 - 2014
		\brief			
		\details		
		\author			Danilo Zannoni (AsYntote)
		\author			Corrado Tumiati (SkyMatrix)
		\copyright		Released under the terms of the GNU General Public License v2<BR>
						[ http://gkript.org/gk_gpl_v2.php ]
*/

#include "pgx.h"

#if ( PGX_VERSION_UTILS == PGX_ENABLE )

	#if ( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PGX_HS_PG PGX_HS_MSG This file is compiling.
	#endif

	//    _pgx_Uint8   gim_check_version	( _pgx_Uint8 maj , _pgx_Uint8 min , _pgx_Uint8 sub ) {
	//    	char	gim_ver[4];
	//    	char	req_ver[4];
	//    	sprintf( gim_ver , "%03d" , PGX_VERCHECK );
	//    	sprintf( req_ver , "%01d%01d%01d" , maj , min , sub );
	//    	if ( atoi( gim_ver ) >= atoi( req_ver ) )
	//    		return PGX_OK;
	//    	else 
	//    		return PGX_NOK;
	//    }

#endif


