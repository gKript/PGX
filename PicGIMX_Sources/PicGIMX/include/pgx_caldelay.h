/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_caldelay.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_caldelay.c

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
		\file		pgx_caldelay.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		Delay functions for PicGIMX.
		\details	Provides delays with acceptable error in seconds, milliseconds and microseconds. The oscillator frequency must be set correctly to obtain correct delays.
		\note		The oscillator frequency must be set correctly in the \ref PGX_CLOCK define to obtain correct delays: \ref hwdelay
					These delay functions are not perfectly accurate. \n Have been written to give to the programmer a delay in the order of time needed with any system clock. \n
					Here is a table of accuracy:
					\htmlonly
					<br><br>
					<table width=50% border=1 >
						<tr align="center">
							<td width=40%><b>pgx_delay_Sec</b></td><td>quite accurate</td>
						</tr>
						<tr align="center">
							<td width=40%><b>pgx_delay_mSec</b></td><td>quite accurate</td>
						</tr>
						<tr align="center">
							<td width=40%><b>pgx_delay_uSec</b></td><td>very inaccurate</td>
						</tr>
					</table>
					\endhtmlonly
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n 
*/

#ifndef _PGIMX_CALDELAY_H_
	#define _PGIMX_CALDELAY_H_

	#include "pgx_compiler.h"		//!< delay functions provided there

	#if	( PGIMX_CAL_DELAY == PGX_ENABLE )

		#if ( PGX_CLOCK_HZ > PGX_MAX_OSC_FREQ_HZ )
			#error	FREQUENCY TOO HIGH FOR THIS MCU.
		#endif

//		#if defined( __XC8 )
			/*!
				A litle offset to fine adjust the delay
			*/
			#define PGX_NINSTUS_OFFSET	0.500           //kmod
//			#define PGX_NINSTUS_OFFSET	5

			/*!
				A macro to obtain 10 usec
			 */
			#define PGX_DELAY_TENUS	Delay10TCYx(  pgx_ninstus )

			extern _pgx_Uint8	pgx_ninstus;		//!< The number of instruction in a usec

			/*!
				\brief			To calculate the number of instruction in a usec.
			 	\attention		Internal use only !
			 	\deprecated		Do not call directly. \n
								Already called in pgx_initialize().
			*/
			void	pgx_delay_NinstusCalc	( void );

			#if ( PGX_DELAY_SEC == PGX_INCLUDE )
				/*!
					\brief		To do a delay in seconds.
					\param		sec	The seconds of delay you want to do, \n
									\a sec > 0
									\a sec <= 255
				*/
				void	pgx_delay_sec			( _pgx_Uint16 sec );
			#endif
			
			#if ( PGX_DELAY_MSEC == PGX_INCLUDE )
				/*!	
					\brief		To do a delay in milliseconds.
					\param		msec	The milliseconds of delay you want to do, \n
									\a msec > 0
									\a msec <= 255
				*/
				void	pgx_delay_msec		( _pgx_Uint16 msec );
			#endif
			
			#if ( PGX_DELAY_USEC == PGX_INCLUDE )
				/*!
					\brief		To do a delay in microseconds.
					\param		usec	The microseconds of delay you want to do, \n
									\a usec > 0 \n
									\a usec <= 65534 \n
					\note		This function provides a very inaccurate delay. \n
									If you need an accuracy delay based on the system clock please write it.
				*/
				void	pgx_delay_usec			( _pgx_Uint16 usec );
			#endif
			
			#if ( PGX_DELAY == PGX_INCLUDE )
				/*!
					\brief		To do a delay in various units of time.
					\param		req_delay	The delay you want to do, \n
									\a req_delay > 0 \n
									\a req_delay <= 255
					\param		unit		The unit of time request. \n
									\a unit = \a PGX_SEC  ||  \a unit = \a PGX_MSEC  ||  \a unit = \a PGX_USEC

					\note		When you use this function with \a PGX_USEC it provides a very inaccurate delay. \n
									If you need an accuracy in uSec delay based on the system clock please write it yourself in asm.
				*/
				void	pgx_delay	( _pgx_Uint16 req_delay , _pgx_Uint8 unit );
			#endif
			
			#if ( ( PGIMX_EVENTS == PGX_ENABLE ) && ( PGX_DELAY_HIGH_PRIORITY == PGX_INCLUDE ) )
				/*!
					\brief		To do a delay in various units of time. This function is uninterruptable.
					\param		req_delay	The delay you want to do, \n
									\a req_delay > 0 \n
									\a req_delay <= 255
					\param		unit		The unit of time request. \n
									\a unit = \a PGX_SEC  ||  \a unit = \a PGX_MSEC  ||  \a unit = \a PGX_USEC
					
					\attention	\b "high priority" means that during the delay \b interrupts \b are \b not \b enabled.

					\note		This function is compiled only if the Interrupts module is enabled.
					
					\note		When you use this function with \a PGX_USEC it provides a very inaccurate delay. \n
									If you need an accuracy in uSec delay based on the system clock please write it yourself in asm. \n
				*/
				void pgx_delay_high_priority( _pgx_Uint16 req_delay , _pgx_Uint8 unit );
			#endif
	#endif
#endif /* _PGIMX_CALDELAY_H_ */

/*!
	\page	SWG_delay		Delay 
	
		\tableofcontents
		
		\image html	clessidra.gif
		
		The \b DELAY module provides a set of functions for delay in different units of time ( seconds, milliseconds, microseconds) but not accuracy. \n
		You only need one parameter for the use of this module : The system frequency   \n \n

		\endcode
		
		\n \n

		\section	delayconf	Module configuration

			\htmlonly <hr> \endhtmlonly
			\endcode
			<p>
			In order to use this module, it must be enabled and configured in: \n
				\arg \b pgx_module_setup_public.h : the main management file for the modules that must be edited to enable only the required modules for your project. \n In this file there are these configurations  : \n \n
					&nbsp;&nbsp;&nbsp;&nbsp; \ref delayconfen  \n
					\n \n \n

				\arg \b pgx_project_setup_public.h : This is the main file to edit the parameters of this module. \n In this file there are these configurations  : \n \n
					&nbsp;&nbsp;&nbsp;&nbsp; \ref delaysfreq

					\n  &nbsp;&nbsp;&nbsp;&nbsp;
				
			\attention	Here is a link to the file: \ref pgx_caldelay.h \n
				This is not a public file and therefore should not be edited. \n
				We suggest that you edit this file only if necessary and only if you know what you are doing. \n
			</p>
			\n \n \n

			\subsection	delayconfen	Module enabling
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGIMX_CAL_DELAY                      PGX_DISABLE
				\endcode
					This define enables or disables the module.<br>
				\htmlonly
					It must be:<br>
				\endhtmlonly
					\arg \b PGX_ENABLE : Delay module enabled.
					\arg \b PGX_DISABLE : Delay module disabled.
			
				\subsubsection	delaymodenref	References
					\li \e File : pgx_module_setup_public.h \n
					\li \e Reference : \ref PGIMX_CAL_DELAY \n
					
			
			\subsection		delaysfreq		System frequency
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGX_CLOCK   48.000
				\endcode

				The \b CORE \b FREQUENCY of the \b MCU in your project. \n Unit of measure is expressed in \e [MHz]. Accuracy: \e X.XXX. \n
				They must be: \n
					\arg \b PGX_CLOCK >= 4.000 : 4 MHz is the minimum clock frequency managed by \b PicGIMX.
					
				By default is set to \b 0.000 \n 

				\subsubsection	delaymodautoref	References
					\li \e File : pgx_project_setup_public.h  
					\li \e Reference : \ref PGX_CLOCK 
					
				\note The working frequency is the \b CORE \b FREQUENCY of the \b MCU in your project. To set it correctly, you need to consider the value of the \b oscillator/crystal and, if present, of the \b PLL.
				
				\attention		4MHz is the minimum clock frequency managed by \b PicGIMX. \n If you set a frequency below 4MHz, the delay functions will definitely be inaccurate.
				
				\htmlonly <br><br> \endhtmlonly

		\section	delaycsdwun		Functions
			\htmlonly <hr> \endhtmlonly
			After it has been enabled and configured the module you can refer to this set of functions to use it. \n

			\htmlonly <br><br> \endhtmlonly

			\subsection	delayprivfunc	Private functions
				\note By \b "private" we mean a function that should not be used in user code. \n In this documentation the private functions are marked as \e Deprecated. \n \b PicGIMX internally uses these functions to properly manage the module. \n Of course you are always free to use them if you think they are useful.

				\arg \b pgx_delay_NinstusCalc() : To calculate the number of instruction in a usec.
					
				\note The working frequency is the \b CORE \b FREQUENCY of the \b MCU in your project. To set it correctly, you need to consider the value of the \b oscillator/crystal and, if present, of the \b PLL.
				
				\attention		4MHz is the minimum clock frequency managed by \b PicGIMX. \n If you set a frequency below 4MHz, the delay functions will definitely be inaccurate.
				
				\htmlonly <br><br> \endhtmlonly
				
			\subsection	delaypubfunc	Public functions
				\endcode
				
				\arg \b pgx_delay_sec() : To do a delay in seconds.
				\arg \b pgx_delay_msec() : To do a delay in milliseconds.
				\arg \b pgx_delay_usec() : To do a delay in microseconds.
				\arg \b pgx_delay_high_priority() : To do a delay in various units of time. This function is uninterruptable. \attention	\b "high priority" means that during the delay \b interrupts \b are \b not \b enabled. \note		This function is compiled only if the Interrupts module is enabled. 
				\arg \b pgx_delay() : To do a delay in various units of time.
				
				\endcode
				
			\htmlonly <br><br> \endhtmlonly
			
*/


