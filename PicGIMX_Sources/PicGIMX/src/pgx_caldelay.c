/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_caldelay.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_caldelay.h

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
		\file		pgx_caldelay.c
		\version	0.5-0
		\date		2002 - 2015
		\brief		Delay functions for PicGIMX
		\author		Danilo Zannoni (AsYntote)
		\author		Corrado Tumiati (SkyMatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#include "pgx.h"

#if ( PGIMX_CAL_DELAY == PGX_ENABLE )

	#if	( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif

//	#if defined( __XC8) )			//kmod added

		/*	XC8: the delays are built on _delay(), which wants a constant number of instruction cycles (Fcy = Fosc / 4).
			The C18 way (cycles measured at run time, pgx_ninstus) is gone: nobody called the calibration, so the
			delays were only right at one clock. Now every length comes from PGX_CLOCK_HZ, at compile time. */
		#define PGX_DELAY_CYCLES_PER_US		( PGX_CLOCK_HZ / 4000000UL )		//!< instruction cycles in 1 us (Fosc >= 4 MHz)
		#define PGX_DELAY_CYCLES_PER_MS		( PGX_CLOCK_HZ / 4000UL )			//!< instruction cycles in 1 ms
		#define PGX_DELAY_USEC_LOOP_CYCLES	7											//!< cycles the loop of pgx_delay_usec() costs per round (measured in gpsim, see tests/delay)
		#define PGX_DELAY_USEC_ROUND		( PGX_DELAY_CYCLES_PER_US > PGX_DELAY_USEC_LOOP_CYCLES ? PGX_DELAY_CYCLES_PER_US - PGX_DELAY_USEC_LOOP_CYCLES : 0 )

		_pgx_Uint8	pgx_ninstus	= 0;			//kept for the old API: not used any more
		_pgx_Uint8	pgx_uninstus = 0;

		void pgx_delay_NinstusCalc( ) {
			//nothing to calibrate any more: kept for the old API
		}

		#if ( PGX_DELAY_SEC == PGX_INCLUDE )
			void pgx_delay_sec( _pgx_Uint16 sec ) {
				while ( sec-- ) {
					_pgx_Uint16 m;
					for( m = 0 ; m < 1000 ; m++ )
						_delay( PGX_DELAY_CYCLES_PER_MS );
				}
			}
		#endif
		
		#if ( PGX_DELAY_MSEC == PGX_INCLUDE )
			void pgx_delay_msec( _pgx_Uint16 msec ) {
				while ( msec-- )
					_delay( PGX_DELAY_CYCLES_PER_MS );
			}
		#endif

		#if ( PGX_DELAY_USEC == PGX_INCLUDE )
			void pgx_delay_usec( _pgx_Uint16 tusec )  {
				while( tusec-- )
					_delay( PGX_DELAY_USEC_ROUND );		//the loop costs about PGX_DELAY_USEC_LOOP_CYCLES: taken off. At 40 MHz a round is 1.1 us (measured, +10 %), never shorter than asked; at low clocks the loop alone is longer than 1 us.
			}
		#endif

		#if ( PGX_DELAY == PGX_INCLUDE )
			void	pgx_delay( _pgx_Uint16 req_delay , _pgx_Uint8 unit ) {
				#if ( PGX_DELAY_SEC == PGX_INCLUDE )
					if ( unit == PGX_SEC )
						pgx_delay_sec( req_delay );
				#endif
				#if ( PGX_DELAY_MSEC == PGX_INCLUDE )
					if ( unit == PGX_MSEC )
						pgx_delay_msec( req_delay );
				#endif
				#if ( PGX_DELAY_USEC == PGX_INCLUDE )
					if ( unit == PGX_USEC )
						pgx_delay_usec( req_delay );
				#endif
			}
		#endif
		
		#if	( ( PGIMX_EVENTS == PGX_ENABLE ) && ( PGX_DELAY_HIGH_PRIORITY == PGX_INCLUDE ) )
			void pgx_delay_high_priority( _pgx_Uint16 req_delay , _pgx_Uint8 unit ) {
				_pgx_Uint8 GIE_state , PIE_state;
				GIE_state = PGX_INTERRUPT_GLOBAL_ENABLE;
				PIE_state = PGX_INTERRUPT_PERIPHERAL_ENABLE;
				if ( GIE_state )
					pgx_event_set( PGX_EVENT_GLOBAL , PGX_DISABLE );
				if ( PIE_state )
					pgx_event_set( PGX_EVENT_PERIPHERAL , PGX_DISABLE );
				#if ( PGX_DELAY_SEC == PGX_INCLUDE )
					if ( unit == PGX_SEC )
						pgx_delay_sec( req_delay );
				#endif
				#if ( PGX_DELAY_MSEC == PGX_INCLUDE )
					if ( unit == PGX_MSEC )
						pgx_delay_msec( req_delay );
				#endif
				#if ( PGX_DELAY_USEC == PGX_INCLUDE )
					if ( unit == PGX_USEC )
						pgx_delay_usec( req_delay );
				#endif
				if ( GIE_state )
					pgx_event_set( PGX_EVENT_GLOBAL , PGX_ENABLE );
				if ( PIE_state )
					pgx_event_set( PGX_EVENT_PERIPHERAL , PGX_ENABLE );
			}
		#endif
#endif


