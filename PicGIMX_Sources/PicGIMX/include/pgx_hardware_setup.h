/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_hardware_setup.h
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
		\file		pgx_hardware_setup.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		The private file for the hardware definitions.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_HARDWARE_SETUP_H_
	#define	_PGIMX_HARDWARE_SETUP_H_

	//-------------------------------------------------
	//	Units. The configuration gives integers with the unit in the name, PGX_CLOCK_HZ [Hz] and PGX_USER_SUPPLY_MV [mV]
	//	(pgx_project_setup_public.h, or pgx_config.h written by the Builder): the preprocessor of XC8 does not accept
	//	decimal numbers in #if. The code keeps using PGX_CLOCK [MHz] and PGX_USER_SUPPLY_VOLT [V], computed here.
	#if defined( PGX_CLOCK ) || defined( PGX_USER_SUPPLY_VOLT )
		#error	PicGIMX >>> Core >>> PGX_CLOCK and PGX_USER_SUPPLY_VOLT are computed now: in pgx_project_setup_public.h set PGX_CLOCK_HZ in [Hz] and PGX_USER_SUPPLY_MV in [mV] (40 MHz = 40000000UL, 5.00 V = 5000)
	#endif
	#define	PGX_CLOCK							( (_pgx_float)PGX_CLOCK_HZ / 1000000.0 )		//!< Core frequency in [MHz], for the code. Set PGX_CLOCK_HZ.
	#define	PGX_USER_SUPPLY_VOLT					( (_pgx_float)PGX_USER_SUPPLY_MV / 1000.0 )	//!< Power supply in [V], for the code. Set PGX_USER_SUPPLY_MV.

		//-------------------------------------------------
		#if ( PGX_USER_SUPPLY_MV == 0 )
		
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> We think this is the first time you have compiled your project with PicGim. First of all you have to set the correct power supply value in pgx_hardware_setup_public.h
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
		
		//-------------------------------------------------
		#if ( PGX_CLOCK_HZ == 0 )
		
			#warning	PicGIMX >>> ERROR !!! >>> Core >>> We think this is the first time you have compiled your project with PicGim. First of all you have to set the correct oscillator MHz value in pgx_hardware_setup_public.h
			#ifndef		PGX_EXIT_ON_ERROR
				#define		PGX_EXIT_ON_ERROR
			#endif
		#endif
#endif


//-------------------------------------------------------------------------------
//    P O W E R   S U P P L Y
//-------------------------------------------------------------------------------

	//-------------------------------------------------
	#if ( PGX_USER_SUPPLY_MV > PGX_MCU_SUPPLY_MV_MAX )

		#warning	PicGIMX >>> ERROR !!! >>> Core >>> The MCU power supply ( PGX_USER_SUPPLY_MV [mV] ) is greater than its maximum specification ( PGX_MCU_SUPPLY_MV_MAX [mV] ).
		#ifndef		PGX_EXIT_ON_ERROR
			#define		PGX_EXIT_ON_ERROR
		#endif
	#else
		#if defined( _GIM_H_ ) && ( PGX_VERBOSE == PGX_ENABLE )
			//-------------------------------------------------
			#if ( PGX_USER_SUPPLY_MV < PGX_MCU_SUPPLY_MV_MIN )

				#warning PicGIMX >>> Core >>> The requested MCU power supply ( PGX_USER_SUPPLY_MV [mV] ) is lower than the correct specification ( PGX_MCU_SUPPLY_MV_MIN [mV] ).
			#else
				#warning PicGIMX >>> Core >>> Set MCU POWER SUPPLY to PGX_USER_SUPPLY_MV [mV]
				#warning PicGIMX >>> Core >>> Make sure that the PGX_USER_SUPPLY_MV [mV] voltage is enough for the clock frequency chosen.
			#endif
		#endif
	#endif


