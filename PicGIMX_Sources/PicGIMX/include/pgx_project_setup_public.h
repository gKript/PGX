/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_project_setup_public.h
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
		\file		pgx_project_setup_public.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		Public file to enter the basic parameters of the project.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This file is defined as public and therefore must be edited for proper configuration of the library.
*/

#ifndef _PGIMX_PROJECT_SETUP_PUBLIC_H_
	#define	_PGIMX_PROJECT_SETUP_PUBLIC_H_

	//	Every value is inside #ifndef: a value written by the PicGIMX Builder in pgx_config.h wins over the one here.
	//	Numbers are integers with the unit in the name (the preprocessor of XC8 does not accept decimal numbers).

	//	P R O J E C T   D E T A I L S
	#ifndef PGX_PROJECT_NAME
		#define PGX_PROJECT_NAME						None					//!< The name of your Project
	#endif
	#ifndef PGX_PROJECT_ORGANIZATION
		#define PGX_PROJECT_ORGANIZATION				None					//!< The name of your Organization
	#endif
	#ifndef PGX_PROJECT_AUTHOR
		#define PGX_PROJECT_AUTHOR					None					//!< Your name or, if you like, your nickname
	#endif
	#ifndef PGX_PROJECT_VERSION_MAJOR
		#define PGX_PROJECT_VERSION_MAJOR			0						//!< The major version of your project
	#endif
	#ifndef PGX_PROJECT_VERSION_MINOR
		#define PGX_PROJECT_VERSION_MINOR			0						//!< The minor version of your project
	#endif
	#ifndef PGX_PROJECT_STATE
		#define PGX_PROJECT_STATE					PGX_DEBUG				//!< Must be: PGX_DEBUG  ||  PGX_RELEASE
	#endif
	#ifndef PGX_PROJECT_DATE
		#define PGX_PROJECT_DATE						01/01/2019				//!< Date of the project
	#endif

	//	H A R D W A R E   C O N F I G   M A I N   S Y S T E M
	#ifndef PGX_CLOCK_HZ
		#define PGX_CLOCK_HZ							40000000UL				//!< The CORE FREQUENCY of the CPU in your project, in [Hz] (40 MHz = 40000000UL).  \note The working frequency is the \b CORE \b FREQUENCY of the \b MCU in your project. To set it correctly, you need to consider the value of the \b oscillator/crystal and, if present, of the \b PLL. The code uses PGX_CLOCK [MHz], computed from this value.	\attention		4MHz is the minimum clock frequency managed by \b PicGIMX. \n If you set a frequency below 4MHz, the delay functions will definitely be inaccurate.
	#endif
	#ifndef PGX_USER_SUPPLY_MV
		#define PGX_USER_SUPPLY_MV					5000					//!< The power supply VOLTAGE of the MCU in your project, in [mV] (5.00 V = 5000). The code uses PGX_USER_SUPPLY_VOLT [V], computed from this value.
	#endif
	#ifndef PGX_USER_SUPPLY_BATTERY
		#define PGX_USER_SUPPLY_BATTERY				PGX_NO					//!< Must be: PGX_YES  ||  PGX_NO
	#endif
	#ifndef PGX_USE_INTERNAL_OSC
		#define PGX_USE_INTERNAL_OSC					PGX_DISABLE				//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
	#endif

	//	S O F T W A R E   C O N F I G   M A I N   S Y S T E M
	#ifndef PGX_POWER_GOOD_DELAY
		#define PGX_POWER_GOOD_DELAY					500						//!< Time delay [ms](16bit), waiting power supply is good, before initialize() PicGIMX; Default is '500'.
	#endif

	//	P I C G I M   B E H A V I O U R
	#ifndef PGX_VERBOSE
		#define PGX_VERBOSE							PGX_ENABLE				//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
	#endif
	#ifndef PGX_SUGGESTION
		#define PGX_SUGGESTION						PGX_DISABLE				//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
	#endif
	#ifndef PGX_PROJECT_INFO_SHOW
		#define PGX_PROJECT_INFO_SHOW				PGX_DISABLE				//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
	#endif

#endif 


