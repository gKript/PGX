/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_ee.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_ee.h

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
		\file		pgx_ee.c
		\version	0.5-0
		\date		2002 - 2015
		\brief		To read and write in the internal EEprom.
		\author		Danilo Zannoni (AsYntote)
		\author		Corrado Tumiati (SkyMatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#include "pgx.h"

#if	( PGIMX_EE == PGX_ENABLE )

	#if ( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif


	void pgx_ee_init( void ) {
		EECON1bits.EEPGD = 0;
		EECON1bits.CFGS = 0;
	}

	#if ( PGX_EE_WRITE == PGX_INCLUDE )
		_pgx_Uint8 pgx_ee_write( _pgx_Uint8 ee_data , _pgx_Uint16 ee_addy ) {
			_pgx_Uint8 GIE_state;
			_pgx_Uint16 count = 0;
			
			#if ( PGX_INTERRUPTS == PGX_ENABLE )
				GIE_state = PGX_INTERRUPT_GLOBAL_ENABLE;
				if ( PGX_INTERRUPT_GLOBAL_ENABLE )
					pgx_event_set( PGX_EVENT_GLOBAL , PGX_DISABLE );
			#endif
			
			EEADR = ee_addy;
			EEDATA = ee_data;
			EECON1bits.WREN = 1;
			EECON2 = 0x55;
			EECON2 = 0xAA;
			EECON1bits.WR = 1;
			while ( EECON1bits.WR );
			EECON1bits.WREN = 0;

			#if ( PGX_INTERRUPTS == PGX_ENABLE )
				if ( GIE_state )
					pgx_event_set( PGX_EVENT_GLOBAL , PGX_ENABLE );
			#endif

			if ( pgx_ee_read( ee_addy ) == ee_data )
				return PGX_OK;
			else
				return PGX_NOK;
		}
	#endif

	#if ( PGX_EE_READ == PGX_INCLUDE )
		char pgx_ee_read( _pgx_Uint16 ee_addy ) {
			_pgx_Uint8 ee_data = 0;
			EEADR = ee_addy;
			EECON1bits.RD = 1;
			ee_data = EEDATA;
			return ee_data;
		}
	#endif

	#if ( PGX_EE_WRITE_BUFFER == PGX_INCLUDE )
		void pgx_ee_write_buffer( _pgx_Uint16 ee_addy , char * buffer , _pgx_Uint16 buflen ) {
			_pgx_Uint8 GIE_state;
			_pgx_Uint16 count = 0;
			EECON1bits.WREN = PGX_ENABLE;
			for( count = 0 ; count < buflen ; count++ )
				pgx_ee_write( *( buffer + count ) , ee_addy + count );
			EECON1bits.WREN = PGX_DISABLE;
		}
	#endif
	
	#if ( PGX_EE_READ_BUFFER == PGX_INCLUDE )
		void pgx_ee_read_buffer( _pgx_Uint16 ee_addy , char * buffer , _pgx_Uint16 buflen ) {
			_pgx_Uint16 count = 0;
			for( count = 0 ; count < buflen ; count++ )
				*( buffer + count ) = pgx_ee_read( ee_addy + count );
		}
	#endif
#endif




		
		



	