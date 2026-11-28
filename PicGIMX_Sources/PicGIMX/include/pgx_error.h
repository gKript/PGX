/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_error.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_error.c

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
		\file		pgx_error.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		To find out which error has occurred.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_ERROR_H_
	#define _PGIMX_ERROR_H_

	#define PGX_ERROR_IS_ENABLE      ( PGIMX_ERROR == PGX_ENABLE )

	#if ( PGIMX_ERROR == PGX_ENABLE )

		enum _pgx_error_state_enum {
                    PGX_ERROR_OK = 100,
                    PGX_ERROR_WARNING,									//!< msg
                    PGX_ERROR_CRITICAL,									//!< non compromette  funz ma avvisa potenzial lo compromette, valori di ritorno potenz non correti
                    PGX_ERROR_ERROR,										//!< fallito qualche config
                    PGX_ERROR_FATAL										//!< blocco totale dell'esecuzione del prg in loop infinito panic con led lamp
		};

		enum _pgx_error_modules_enum {
                    PGX_ERROR_SPI = 10,
					PGX_ERROR_I2C,
					PGX_ERROR_ADC,
					PGX_ERROR_TIMER,
					PGX_ERROR_PWM,
					PGX_ERROR_FTOA,
					PGX_ERROR_SENSOR,
					PGX_ERROR_RTC_DS1302,
					PGX_ERROR_GCP,
					PGX_ERROR_AMG88XX,
					PGX_ERROR_SSP
                };

		extern _pgx_Uint32_VAL			pgx_error_state;					//!<	The ERROR registry

		#define	PGX_ERROR_MODULE			pgx_error_state.byte.LB			//!<	The MODULE coded by the _pgmodules_code_enum enumerator
		#define	PGX_ERROR_CODE			pgx_error_state.byte.HB			//!<	The error code returned by the caller function
		#define	PGX_ERROR_SEVERITY		pgx_error_state.byte.MB			//!<	May be one of this :  OK, WARNING, CRITICAL, ERROR or FATAL

		/*!
		 *  \brief This function initializes the error handler module.
		 */
		void	pgx_error_init( void );

		/*!
		 *  \brief This function converts the severity to a string.
		 */
		const char *	pgx_error_severity_str( _pgx_Uint8 severity );

		#if ( PGX_ERROR_LED_PRESENT == PGX_YES )
			/*!
			 *  \brief This function sets the LED blink timing (for internal use).
			 */
			 void	pgx_error_led_sequence ( void );

			/*!
			 *  \brief This function stops the program flow in an infinite loop. If a LED is present and correctly set ( pgx_hardware_setup_public.h ) it will blink quickly several times and pause.
			 */
			void	pgx_error_led( void );
		#endif

		void			pgx_error_set( _pgx_Uint8 module , _pgx_Uint8 code , _pgx_Uint8 severity );
		char *	pgx_error_code_to_module( _pgx_Uint8 module );
		
	#endif
#endif /* _PGIMX_EE_H_ */

/*!
	\page	SWG_error	Error manager

		\tableofcontents

		\image	html	error.png

		The \b ERROR \b HANDLING \b MODULE takes care, in case of error, to set correctly three variables useful for the user to understand in detail what the error means. \n
		The three variables are the following : \n
			\arg \ref PGX_ERROR_MODULE	: The caller MODULE described by the \ref _pgmodules_code_enum enumerator. \n
			\arg \ref PGX_ERROR_CODE		: The error code returned by the caller function. \n
			\arg \ref PGX_ERROR_SEVERITY	: One of those indicated by the following enumerator: :  \ref _pgx_error_state_enum

		The severity Critical produces a blink (about 800mS) on LED assigned to debugging before resuming normal execution. \n
		The severity Error produces three flashes (about 800mS each one) on the LED assigned to debugging before resuming normal execution. \n
		The severity Fatal move into an infinite loop (about 800mS each one) on the LED assigned to the debugging and if it also enabled the LCD display the module and error code will be written. \n

		\warning		A FATAL error will produce an infinite loop only if you have set the LED to report errors. \n If enabled, all interrupts are disabled.

		\endcode
			\n \n \n

		\section	qsderrorconf	Module configuration

			\htmlonly <hr> \endhtmlonly
			\endcode
			<p>
			In order to use this module, it must be enabled and configured in: \n
				\arg \b pgx_module_setup_public.h : the main management file for the modules that must be included in the project. \n 
					In this file there are these configurations  : \n \n
					&nbsp;&nbsp;&nbsp;&nbsp; \ref fewtimerconfenm  \n
					&nbsp;&nbsp;&nbsp;&nbsp; \ref dwjp2cnbperroren  \n
					\n \n \n
				\arg \b pgx_hardware_setup_public.h : where are collected configuration details for the indicator LED. \n
						In this file there are these configurations  : \n \n
						&nbsp;&nbsp;&nbsp;&nbsp; \ref dwjp2cnbperrorset \n
						 \n \n &nbsp;&nbsp;&nbsp;&nbsp;

			\warning	This module requires \b DEBUG mode to be activated. \n
						\code
							#define PGX_PROJECT_STATE					PGX_DEBUG
						\endcode
						This setting is in this file : \ref pgx_project_setup_public.h

			\n \n

			\attention	For software reference, please read the documentation about \b pgx_error.h . \n
						This is \b not a file defined as \b public and therefore it would not be edited. \n
						We suggest that you edit this file only if necessary and only if you know what you are doing.
			</p>

  			\n \n 

			\subsection	fewtimerconfenm		Module enabling
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGIMX_ERROR							PGX_ENABLE
				\endcode
					This define enables or disables the module.<br>
				\htmlonly
					It must be:<br>
				\endhtmlonly
					\arg \b PGX_ENABLE : Timer module enabled.
					\arg \b PGX_DISABLE : Timer module disabled.
					\endcode

				\subsubsection	errormodenref		References
					\li \e File : pgx_module_setup_public.h \n
					\li \e Reference : \ref PGIMX_ERROR \n

			\subsection	dwjp2cnbperroren	Indicator LED enabling
				\htmlonly <hr> \endhtmlonly
				\code
					#define	PGX_ERROR_LED_PRESENT			PGX_YES
				\endcode
					These defines enable or disable the indicator LED. \n
					They must be: \n
					\arg \b PGX_ENABLE			: Indicator LED is present and enabled.
					\arg \b PGX_DISABLE			: Indicator LED is NOT present.

				\subsubsection	errorchenreflen		References
					\li \e File : pgx_module_setup_public.h \n
					\li \e Reference : \ref PGX_ERROR_LED_PRESENT \n

			\subsection	dwjp2cnbperrorset	Indicator LED setting
				\htmlonly <hr> \endhtmlonly
				\code
					#define	PGX_ERROR_LED						L_B0
					#define	PGX_ERROR_LED_TRIS					T_B0
				\endcode
					These defines enable or disable the indicator LED. \n
					They may be: \n
					\arg For \ref PGX_ERROR_LED		: A LAT bit correctly defined in relation to the MCU used. \n
					e.g. : L_B0
					\arg For \ref PGX_ERROR_LED_TRIS : The TRIS bits used for \ref PGX_ERROR_LED . \n
					e.g. : T_B0

				\subsubsection	errorchensetref		References
					\li \e File : pgx_hardware_setup_public.h \n
					\li \e Reference : \ref PGX_ERROR_LED_PRESENT \n


		\section	fdwerrorcsdwfun		Functions
			\htmlonly <hr> \endhtmlonly
			After it has been enabled and configured the module you can refer to this set of functions to use it. \n

			\htmlonly <br> \endhtmlonly

			\subsection	errorprivfunc	Private functions
				\note By \b "private" we mean a function that should not be used in user code. \n In this documentation the private functions are marked as \e Deprecated. \n \b PicGIMX internally uses these functions to properly manage the module. \n Of course you are always free to use them if you think they are useful.

				\arg \b pgx_error_init() : This is the initialization function of the Timer handler module.

				\htmlonly <br><br> \endhtmlonly

			\subsection	timerpubfunc	Public functions
				\endcode

				\arg \b pgx_timer_set() : Allows to configure the timer selected by timer_id parameter and calculates the limit values.
				\arg \b pgx_timer_start() : Starts the timer selected by the timer_id parameter.
				\arg \b pgx_timer_stop() : Stops the timer selected by the timer_id parameter.
				\arg \b pgx_timer_reg_current_value() : Converts the value of the timer contained in the two 8-bit registers (TMRxH and TMRxL) in a 16-bit value.

				\endcode

			\htmlonly <br><br> \endhtmlonly
			
*/


