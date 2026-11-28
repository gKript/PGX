/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_spi.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_spi.h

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
		\file		pgx_spi.c
		\version	0.5-0
		\date		2002 - 2015
		\brief		A more confortable way to configure the SPI device.
		\author		Danilo Zannoni (AsYntote)
		\author		Corrado Tumiati (SkyMatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/


#include "pgx.h"

#if ( PGIMX_SPI == PGX_ENABLE )

	#if ( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif

	void	pgx_spi_open( _pgx_Uint8 portnumber , _pgx_Uint8 sync_mode , _pgx_Uint8 bus_mode , _pgx_Uint8 smp_phase ) {
		switch( portnumber ) {
			#ifndef	PGIMX_P18F97J60
			case PGX_SPI_0:
			{
				if ( ! SSPCON1bits.SSPEN ) {
                                    OpenSPI( sync_mode , bus_mode , smp_phase );
                                    #if PGX_ERROR_IS_ENABLE
                                        pgx_error_set( PGX_ERROR_SPI , PGX_OK , PGX_ERROR_OK );
                                    #endif
				} else {
                                    Nop();
                                    #if PGX_ERROR_IS_ENABLE
                                        pgx_error_set( PGX_ERROR_SPI , PGX_SPI_ALREADY_OPEN , PGX_ERROR_WARNING );
                                    #endif
                                }
			}
			#else	
			case PGX_SPI_0:
			{
				if ( ! SSP1CON1bits.SSPEN ) {
					OpenSPI( sync_mode , bus_mode , smp_phase );
                                    #if PGX_ERROR_IS_ENABLE
                                        pgx_error_set( PGX_ERROR_SPI , PGX_OK , PGX_ERROR_OK );
                                    #endif
				} else {
                                    Nop();
                                    #if PGX_ERROR_IS_ENABLE
                                        pgx_error_set( PGX_ERROR_SPI , PGX_SPI_ALREADY_OPEN , PGX_ERROR_WARNING );
                                    #endif
                                }
			}
			case PGX_SPI_1:
			{
				if ( ! SSP2CON1bits.SSPEN ) {
					OpenSPI1( sync_mode , bus_mode , smp_phase );
                                    #if PGX_ERROR_IS_ENABLE
                                        pgx_error_set( PGX_ERROR_SPI , PGX_OK , PGX_ERROR_OK );
                                    #endif
				} else {
                                    Nop();
                                    #if PGX_ERROR_IS_ENABLE
                                        pgx_error_set( PGX_ERROR_SPI , PGX_SPI_ALREADY_OPEN , PGX_ERROR_WARNING );
                                    #endif
                                }
			}
//                        case PGX_SPI_2 : {
//                                if ( ! SSP3CON1bits.SSPEN ){
//                                        OpenSPI2(sync_mode, bus_mode, smp_phase);
//                                    #if PGX_ERROR_IS_ENABLE
//                                        pgx_error_set( PGX_ERROR_SPI , PGX_OK , PGX_ERROR_OK );
//                                    #endif
//				} else {
//                                    Nop();
//                                    #if PGX_ERROR_IS_ENABLE
//                                        pgx_error_set( PGX_ERROR_SPI , PGX_SPI_ALREADY_OPEN , PGX_ERROR_WARNING );
//                                    #endif
//                                }
//                        }

			#endif
			default: {
                            Nop();
                            #if PGX_ERROR_IS_ENABLE
                                pgx_error_set( PGX_ERROR_SPI , PGX_SPI_ERROR , PGX_ERROR_ERROR );
                            #endif
			}
		}
	}


	void	pgx_spi_reopen( _pgx_Uint8 portnumber , _pgx_Uint8 sync_mode , _pgx_Uint8 bus_mode , _pgx_Uint8 smp_phase ) {
                pgx_spi_close( portnumber );
		switch( portnumber ) {
			case PGX_SPI_0:
			{
                            OpenSPI( sync_mode , bus_mode , smp_phase );
                            #if PGX_ERROR_IS_ENABLE
                                pgx_error_set( PGX_ERROR_SPI , PGX_OK , PGX_ERROR_OK );
                            #endif
			}
			#ifdef	PGIMX_P18F97J60
			case PGX_SPI_1:
			{
                            OpenSPI1( sync_mode , bus_mode , smp_phase );
                            #if PGX_ERROR_IS_ENABLE
                                pgx_error_set( PGX_ERROR_SPI , PGX_OK , PGX_ERROR_OK );
                            #endif
			}
			#endif
			default:
			{
                            Nop();
                            #if PGX_ERROR_IS_ENABLE
                                pgx_error_set( PGX_ERROR_SPI , PGX_SPI_ERROR , PGX_ERROR_ERROR );
                            #endif
			}
		}
	}


	void	pgx_spi_close( _pgx_Uint8 portnumber ) {
		switch( portnumber ) {
			#ifndef	PGIMX_P18F97J60
			case PGX_SPI_0: {
				if ( SSPCON1bits.SSPEN ) {
					CloseSPI( );
					#if PGX_ERROR_IS_ENABLE
					    pgx_error_set( PGX_ERROR_SPI , PGX_OK , PGX_ERROR_OK );
					#endif
				} else {
					Nop();
					#if PGX_ERROR_IS_ENABLE
					    pgx_error_set( PGX_ERROR_SPI , PGX_SPI_ALREADY_CLOSE , PGX_ERROR_WARNING );
					#endif
				}
			}
			#else	
			case PGX_SPI_0: {
				if ( SSP1CON1bits.SSPEN ) {
					CloseSPI( );
					return PGX_OK;
				} else
					return PGX_SPI_ALREADY_CLOSE;
			}
			case PGX_SPI_1: {
				if ( SSP2CON1bits.SSPEN ) {
					CloseSPI1( );
					return PGX_OK;
				} else
					return PGX_SPI_ALREADY_CLOSE;
			}
			#endif
			default: {
				Nop();
				#if PGX_ERROR_IS_ENABLE
				    pgx_error_set( PGX_ERROR_SPI , PGX_SPI_ERROR , PGX_ERROR_ERROR );
				#endif
			}
		}
	}
#endif	


