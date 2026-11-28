//
// pgx_buzzer.c
//
// picGim  -  Generic Information Manager for Pic 18 family uControllers 
// Version 0.5-x
// AsYntote - SkyMatrix
//
/*#############################################################################

	Copyright (C) 2002, 2011 
	Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	This file is part of picGim library.

	picGim is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.

	picGim is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with picGim; if not, PGX_WRITE to the Free Software
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

#############################################################################*/

#include "../include/pgx_includes.h"
#include "../include/pgx_sblcd_master.h"


#ifdef	PGIMX_SBLCD_MASTER

	#include "../include/pgx_caldelay.h"
	
	void pgx_generic_Str2Ram( static _pgx_int8 *dest , static _pgx_int8 rom *src ) {
		while ((*dest++ = *src++) != '\0') ;
	}

	
	void	pgx_sblcd_mv1_Init( void ) {
		TRIS_M_SBLCD_ERROR	= PGX_IN;
		TRIS_M_SBLCD_BUSY		= PGX_IN;
		TRIS_M_SBLCD_CLK		= PGX_OUT;
		TRIS_M_SBLCD_DATA		= PGX_OUT;
		TRIS_M_SBLCD_EN			= PGX_OUT;
		M_SBLCD_EN				= 0;
		M_SBLCD_DATA			= 0;
		M_SBLCD_CLK				= 0;
		pgx_sblcd_mv1_SendCommand(	SBLCD_COMM_RESET );
		pgx_sblcd_v1_WaitBusyUp();
		pgx_delay_Sec( 1 );
		pgx_sblcd_mv1_SendCommand(	SBLCD_COMM_TESTERROR );
		pgx_delay_Sec( 1 );
		pgx_sblcd_mv1_SendCommand(	SBLCD_COMM_RESERROR );
	}

	
	void pgx_sblcd_mv1_ClkPulse() {
		M_SBLCD_CLK = 1;
		Delay100TCYx(25);
		M_SBLCD_CLK = 0;
	}

	
	void pgx_sblcd_mv1_WaitBusyDown() {
		while ( M_SBLCD_BUSY );
//			Nop();
	}

	
	void pgx_sblcd_mv1_WaitBusyUp() {
		while ( ! M_SBLCD_BUSY );
//			Nop();
	}


	void pgx_sblcd_mv1_Delay( void ) {
//		Delay10KTCYx(15);
		pgx_delay_mSec( 1 );
	}


	_pgx_int8	pgx_sblcd_mv1_Puts( rom _pgx_int8 * to_lcd ) {
		_pgx_int8 strbuffer[50];
		_pgx_int16 i;	
		strcpypgm2ram( strbuffer, to_lcd );
		for( i = 0 ; i < strlen( strbuffer ) ; i++ )
			pgx_sblcd_mv1_SendData( strbuffer[i] );
		return 1;
	}

	_pgx_int8	pgx_sblcd_mv1_ClrRow( _pgx_Uint8 row ) {
		_pgx_int8 i;
		if ( row != SBLCD_COMM_CLR_CURR )
			pgx_sblcd_mv1_SendCommand(	row );
		for( i = 0 ; i < 40 ; i++ )
			pgx_sblcd_mv1_SendData( ' ' );
		return 1;
	}



	_pgx_int8	pgx_sblcd_mv1_PutsRam( _pgx_int8 * to_lcd ) {
		_pgx_int16 i;
		for( i = 0 ; i < strlen( to_lcd ) ; i++ )
			pgx_sblcd_mv1_SendData( to_lcd[i] );
		return 1;
	}

	_pgx_int8 pgx_sblcd_mv1_SendData( _pgx_Uint8 to_send ) {
		_pgx_Uint8 tmp;
		_pgx_int16 loop;
		tmp = to_send; 
		pgx_sblcd_v1_WaitBusyDown();
		M_SBLCD_EN   = 1;
		M_SBLCD_DATA = 1;	//	1  = data
		sblcd_clk_pulse();
		sblcd_delay();
		for ( loop = 0 ; loop < 8 ; loop++ ) {
			tmp = to_send;
			tmp >>= loop;
			tmp &= 0b00000001;
			if ( tmp )
				M_SBLCD_DATA = 1;
			else
				M_SBLCD_DATA = 0;
			sblcd_delay();
			sblcd_clk_pulse();
		}
		M_SBLCD_DATA = 0;
		M_SBLCD_EN   = 0;
		sblcd_delay();
	}


	void pgx_sblcd_mv1_SendCommand( _pgx_Uint8 to_send ) {
		_pgx_Uint8 tmp;
		_pgx_int16 loop;
		tmp = to_send;
		pgx_sblcd_v1_WaitBusyDown();
		M_SBLCD_EN   = 1;
		M_SBLCD_DATA = 0;	//	0  = command
		sblcd_clk_pulse();
		sblcd_delay();
		for ( loop = 0 ; loop < 8 ; loop++ ) {
			tmp = to_send;
			tmp >>= loop;
			tmp &= 0b00000001;
			if ( tmp )
				M_SBLCD_DATA = 1;
			else
				M_SBLCD_DATA = 0;
			sblcd_delay();
			sblcd_clk_pulse();
		}
		M_SBLCD_DATA = 0;
		M_SBLCD_EN   = 0;
		sblcd_delay();
	}

	_pgx_Uint8 pgx_sblcd_mv1_GetCommand( void ) {
		_pgx_Uint8 tmp = 0; 
		_pgx_int16 loop;
		pgx_sblcd_v1_WaitBusyDown();
		TRIS_M_SBLCD_CLK = 1;
		TRIS_M_SBLCD_DATA = 1;
		M_SBLCD_EN   = 1;
		for ( loop = 0 ; loop < 8 ; loop++ ) {
			while( M_SBLCD_CLK != 1 ) ;
			if ( M_SBLCD_DATA == 1 )
				tmp += 1;
			tmp <<= 1;
			while( M_SBLCD_CLK != 0 ) ;
		}
		M_SBLCD_DATA = 0;
		M_SBLCD_EN   = 0;
		TRIS_M_SBLCD_CLK = 0;
		TRIS_M_SBLCD_DATA = 0;
		sblcd_delay();
		return tmp;
	}



	void pgx_sblcd_mv1_ResetError( void ) {
		pgx_sblcd_mv1_SendCommand( SBLCD_COMM_RESERROR );
	}

	
#endif
