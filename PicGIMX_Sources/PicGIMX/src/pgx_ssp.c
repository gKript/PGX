/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_ssp.c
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
		\file		pgx_ssp.c
		\version	0.5-0
		\date		2002 - 2017
		\brief		A simple serial protocol
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This file is defined as public and therefore must be edited for proper configuration of the library.
*/

//--------------------------------------------------------------------------
// SSP - (S)imple (S)erial (P)rotocol
//--------------------------------------------------------------------------
// TX send: 'K'(1[B]) + #Byte(2[B]) + Data('#Byte'[B]) + Crc(1[B]) + 'X'(1[B])
// RX send: 'k'(1[B])                                                'x'(1[B])
//--------------------------------------------------------------------------
// 'K'		= Header
// 'k'		= Header Reply
// Data		= Data bytes to send
// #Byte	= # of data byte to send
// 'X'		= Footer
// 'x'		= Footer Reply
//--------------------------------------------------------------------------

#include "pgx.h"

#if ( PGIMX_SSP == PGX_ENABLE )

	#if	( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif
	
	_pgx_Uint8	pgx_ssp_error;

	//---[ Init ]---
	void	pgx_ssp_init( void ) {
		pgx_ssp_error = PGX_SSP_NO_ERROR;
		pgx_ssp_empty_serial( );
	}
	
	//---[ Empty ]---
	void	pgx_ssp_empty_serial( void ) {
		//--------------------------------------------------------------------------
		while( DataRdyUSART() ) {
			ReadUSART();
		}
	}

	//---[ Send Byte ]---
	void	pgx_ssp_send_byte( _pgx_Uint8 pgx_ssp_sbyte ) {
		//--------------------------------------------------------------------------
		while( BusyUSART() );
		WriteUSART( pgx_ssp_sbyte );
	}
	
	//---[ Read Byte ]---
	_pgx_Uint8	pgx_ssp_read_byte( void ) {
		//--------------------------------------------------------------------------
		//	Returns read byte || ( PGX_NOK && set error )
		//--------------------------------------------------------------------------
		#if ( PGX_SSP_RX_MODE == PGX_NOT_BLOCKING )
			_pgx_Uint16	pgx_ssp_timeout;
			pgx_ssp_timeout = PGX_SSP_RXTIMEOUT;
		#endif
		pgx_delay( PGX_SSP_RXDELAY , PGX_MSEC );
		while( 1 ) {
			if( DataRdyUSART() ) {				
				pgx_ssp_error = PGX_SSP_NO_ERROR;
				return( ReadUSART( ) );
			}
			else {
				#if ( PGX_SSP_RX_MODE == PGX_BLOCKING )
					continue;
				#endif
				#if ( PGX_SSP_RX_MODE == PGX_NOT_BLOCKING )
					if( pgx_ssp_timeout ) {
						pgx_delay( 1 , PGX_MSEC );
						pgx_ssp_timeout--;
					}
					else {
						pgx_ssp_error = PGX_SSP_ERROR_RX_TIMEOUT;
						return( PGX_NOK );
					}
				#endif
			}
		}
	}

	//---[ Tx Data ]---
	_pgx_Uint8	pgx_ssp_tx( _pgx_Uint8 * pgx_ssp_tx_buffer , _pgx_Uint16 pgx_ssp_tx_length ) {
		//--------------------------------------------------------------------------
		//	pgx_ssp_tx_length: Min = 1, Max = 65535 ( = 2^16 - 1)
		//	Returns PGX_OK || ( PGX_NOK && set error )
		//--------------------------------------------------------------------------
		_pgx_Uint8		tindex = 0;
		_pgx_Uint16_VAL	tx_length;
		_pgx_Uint8		tx_crc;
		
		tx_length.Val = pgx_ssp_tx_length;
		
		//---[ Header ]---
		pgx_ssp_send_byte( PGX_SSP_CONTROL_HEADER );
		if( pgx_ssp_read_byte() !=  PGX_SSP_CONTROL_HEADER_REPLY ) {
			pgx_ssp_error = PGX_SSP_ERROR_WRONG_HEADER_REPLY;
			return( PGX_NOK );
		}				
		
		//---[ Length ]---
		pgx_ssp_send_byte( tx_length.byte.HB );
		pgx_ssp_send_byte( tx_length.byte.LB );
		
		//---[ Data ]---
		for( tindex = 0; tindex < pgx_ssp_tx_length ; tindex++ ) {
			pgx_ssp_send_byte( *( pgx_ssp_tx_buffer + tindex ) );
		}
		
		//---[ Crc ]---
		#if( PGX_SSP_CRC_ENABLE == PGX_ENABLE )
			tx_crc = pgx_crc_8( pgx_ssp_tx_buffer, pgx_ssp_tx_length );
			pgx_ssp_send_byte( tx_crc );
		
			if( pgx_ssp_read_byte() !=  PGX_SSP_OK_CRC ) {
				pgx_ssp_error = PGX_SSP_ERROR_CRC;
				return( PGX_NOK );
			}
		#endif
		
		//---[ Footer ]---
		pgx_ssp_send_byte( PGX_SSP_CONTROL_FOOTER );	
		if( pgx_ssp_read_byte() != PGX_SSP_CONTROL_FOOTER_REPLY ) {
			pgx_ssp_error = PGX_SSP_ERROR_WRONG_FOOTER_REPLY;
			return( PGX_NOK );			
		}
		pgx_ssp_error = PGX_SSP_NO_ERROR;
		return( PGX_OK );
	}
	
	//---[ Rx Data ]---
	_pgx_Uint8	pgx_ssp_rx( _pgx_Uint8 * pgx_ssp_rx_buffer ) {
		//--------------------------------------------------------------------------
		//	Returns PGX_OK || ( PGX_NOK && set error )
		//--------------------------------------------------------------------------
		_pgx_Uint8		rindex;
		_pgx_Uint16_VAL	rx_length;
		_pgx_Uint8		rx_crc;
		
		//---[ Header ]---
		if( pgx_ssp_read_byte() != PGX_SSP_CONTROL_HEADER ) {
			pgx_ssp_error = PGX_SSP_ERROR_WRONG_HEADER;
			return( PGX_NOK );
		}
		pgx_ssp_send_byte( PGX_SSP_CONTROL_HEADER_REPLY );

		//---[ Length ]---
		rx_length.byte.HB = pgx_ssp_read_byte( );
		rx_length.byte.LB = pgx_ssp_read_byte( );		
		
		//---[ Data ]---
		for( rindex = 0; rindex < rx_length.Val ; rindex++ ) {
			*( pgx_ssp_rx_buffer + rindex ) = pgx_ssp_read_byte();	
		}
		
		//---[ Crc ]---
		#if( PGX_SSP_CRC_ENABLE == PGX_ENABLE )
			rx_crc = pgx_crc_8( pgx_ssp_rx_buffer, rx_length.Val );
			if( pgx_ssp_read_byte() != rx_crc ) {
				pgx_ssp_error = PGX_SSP_ERROR_CRC;
				pgx_ssp_send_byte( PGX_SSP_ERROR_CRC );
				return( PGX_NOK );
			}
			pgx_ssp_send_byte( PGX_SSP_OK_CRC );
		#endif
		
		//---[ Footer ]---
		if( pgx_ssp_read_byte() != PGX_SSP_CONTROL_FOOTER ) {
			pgx_ssp_error = PGX_SSP_ERROR_WRONG_FOOTER;
			return( PGX_NOK );
		}
		pgx_ssp_send_byte( PGX_SSP_CONTROL_FOOTER_REPLY );
		pgx_ssp_error = PGX_SSP_NO_ERROR;
		return( PGX_OK );
	}
	
	//---[ Crc_8 ]---
	_pgx_Uint8 pgx_crc_8( _pgx_Uint8 * pgx_crc8_data, _pgx_Uint16 pgx_crc8_length) {
		//--------------------------------------------------------------------------
		_pgx_Uint8	crc = 0x00;
		_pgx_Uint8	amount;
		_pgx_Uint8	data;
		_pgx_Uint8	sdx;
		_pgx_Uint16	idx;
		
		for( idx = 0 ; idx < pgx_crc8_length ; idx++ ) {
			data = *pgx_crc8_data;
			for( sdx = 8 ; sdx ; sdx-- ) {
				amount = ( crc ^ data ) & 0x01;
				crc >>= 1;
				if ( amount ) {
					crc ^= 0x8C;
				}
				data >>= 1;
			}
			pgx_crc8_data++;
		}
		return( crc );
	}

#endif




