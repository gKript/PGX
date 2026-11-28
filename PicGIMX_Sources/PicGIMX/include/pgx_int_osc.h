/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_int_osc.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_int_osc.c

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
		\file		pgx_int_osc.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		To easily use the internal oscillator.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_INT_OSC_H_
	#define _PGIMX_INT_OSC_H_

	#if	( PGX_USE_INTERNAL_OSC == PGX_ENABLE )

		/*!
			\brief			This function initializes properly the registers for the internal oscillator.
			\warning		Internal use only !
			\deprecated		Do not call directly. Already called in pgx_initialize().
		 */
		void pgx_internal_osc_init( void );					//!< Return PGX_INTERNAL_OSC_CONFIGURED defined on success.
		
	#endif
#endif

/*!
	\page	HWI_intosc		Internal oscillator

		\tableofcontents
	
		All members of the <b> PIC18F </b> MCU family have an internal oscillator, which can be useful in many applications, for example where you need as few external components as possible, or want to test the device quickly. \n
		To enable the internal oscillator, please set to \ref PGX_ENABLE the define \ref PGX_USE_INTERNAL_OSC in the file: \ref pgx_project_setup_public.h . \n
		If possible, the frequency of the internal oscillator, will be set to the maximum value. \n

		\n \n

		\section	intoscconf	Module configuration
			\htmlonly <hr> \endhtmlonly
			\endcode
			
			<p>
			To use this module, just enable it. \n
				
			\attention	Here is a link to the file: \ref pgx_int_osc.h . \n
					This is NOT a file defined as PUBLIC and therefore it would not be edited. \n
					It is advisable to edit this file only if necessary and only if you know what you are doing. \n
			</p>
			\n \n \n

			\subsection	intoscconfen	Module enabling
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGX_USE_INTERNAL_OSC					PGX_DISABLE
				\endcode
					This define enables or disables the module.<br>
				\htmlonly
					It must be:<br>
				\endhtmlonly
					\arg \b PGX_ENABLE : Iternal oscillator enabled.
					\arg \b PGX_DISABLE : Iternal oscillator disabled.
					
				\note	When this module is enabled, the value of \ref PGX_CLOCK is ignored.
			
				\subsubsection	intoscmodenref	References
					\li \e File : pgx_project_setup_public.h \n
					\li \e Reference : \ref PGX_USE_INTERNAL_OSC \n
					
			
		
		
		
 */


 