/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_serial.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_serial.c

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
		\file		pgx_serial.h
		\version	0.5-0
		\date		2002 - 2015
		\brief			Automatically configures the USART.
		\details		Calculates the parameters needed to obtain the baud rate defined by the user, or automatically searches for the highest.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_SERIAL_H_
	#define _PGIMX_SERIAL_H_

	#if ( PGIMX_SERIAL == PGX_ENABLE )

//        #include <plib/usart.h>

		//---[ Baudrate ]---
		#define PGX_SERIAL_BAUDRATE_300						300				//!< Baudrate value. The relative index is: 8
		#define PGX_SERIAL_BAUDRATE_1200						1200			//!< Baudrate value. The relative index is: 7
		#define PGX_SERIAL_BAUDRATE_2400						2400			//!< Baudrate value. The relative index is: 6
		#define PGX_SERIAL_BAUDRATE_4800						4800			//!< Baudrate value. The relative index is: 5
		#define PGX_SERIAL_BAUDRATE_9600						9600			//!< Baudrate value. The relative index is: 4
		#define PGX_SERIAL_BAUDRATE_19200					19200			//!< Baudrate value. The relative index is: 3
		#define PGX_SERIAL_BAUDRATE_38400					38400			//!< Baudrate value. The relative index is: 2
		#define PGX_SERIAL_BAUDRATE_57600					57600			//!< Baudrate value. The relative index is: 1
		#define PGX_SERIAL_BAUDRATE_115200					115200			//!< Baudrate value. The relative index is: 0
		
		#define PGX_SERIAL_BAUDRATE_VALUE_QUANTITY			9				//!< How many baudrate value are available
		//---[ END Baudrate ]---

		//---[ Errors ]---	
		#define PGX_SERIAL_ERROR_BAUDRATE_NOT_FOUND			-1				//!< System clock too slow, or accuracy too close.
		//---[ END Errors ]---
		
		//---[ Prototypes ]---
		/*!
			\brief			This function properly initializes the SERIAL module. \n
							This module uses the serial device EUSART in asynchronous mode.
			\attention		Internal use only !
			\return			\b PGX_OK : if the initialization was successful. \n
							\b PGX_SERIAL_ERROR_BAUDRATE_NOT_FOUND : if the initialization has failed. \n
								It was not possible to correctly calculate the baud rate according to the set parameters.
			\param			Nothing.
			\deprecated		Do not call directly. \n
							Already called in pgx_initialize().
		*/
		_pgx_int8 	pgx_serial_init							( void );
		
		/*!
			\brief			Opens the serial device.
			\return 		Nothing.
			\param			Nothing.
		*/
		void 		pgx_serial_open							( void );
		
		/*!
			\brief			Closes the serial device.
			\return 		Nothing.
			\param			Nothing.
		*/
		void	 	pgx_serial_close							( void );
		void			pgx_serial_write_byte				( _pgx_Uint8 pgx_data );	//!< Sends one byte (blocking)
		_pgx_Uint8	pgx_serial_read_byte				( void );					//!< Waits for one byte and returns it (blocking)
		
		/*!
			\brief			Converts the value of an index in the corresponding value of the baud-rate.
			\attention		Internal use only !
			\return 		Returns the value of the baud-rate as a function of the index.
			\param			pgx_serial_baudrate_index			The value of the index.
		*/
		_pgx_Uint32	pgx_serial_baudrate_converter			( _pgx_Uint8 pgx_serial_baudrate_index );
		
		/*!
			\brief			Notifies that the configuration of the serial device was successful. \n
							It can operate on a pin or on display.
			\attention		Internal use only !
			\return 		Nothing.
			\param			Nothing.
		*/
		void		pgx_serial_debug_ok						( void );
		
		/*!
			\brief			Notifies that the configuration of the serial device has failed. \n
							It can operate on a pin or on display.
			\attention		Internal use only !
			\return 		Nothing.
			\param			Nothing.
		*/
		void		pgx_serial_debug_fail					( void );
		//---[ END Prototypes ]---
		
	#endif
#endif /* _PGIMX_SERIAL_H_ */

/*!	\page 		HWI_serial			Serial [EUSART]

		\tableofcontents

		\image html	serial.png
		
		The \b SERIAL module provides a set of functions to easily configure and manage asynchronous serial device (EUSART). \n 
		The only configurable mode is 8N1: 8 bits, no parity, 1 stop bit. \n \n

 		The serial device can be configured in three ways: \n
			\arg \b MANUAL : Directly specify the values of the registers. Only set the necessary parameters.
			\arg \b SEMI-AUTOMATIC : The value of the baud rate is set as explicitly required. Only set the necessary parameters.
			\arg \b AUTOMATIC : The maximum speed will be calculated and set. Only set the necessary parameters.

		In automatic and semi-automatic mode, the calculations are performed according to the required accuracy
		(expressed as a percentage) and other parameters. \n \n
		If the configuration fails, try increasing the tolerance. \n
		Refer to the respective datasheets of the micro-controller to the order of magnitude of the precision obtainable. \n \n

		\htmlonly
			<br><br>
		\endhtmlonly


 		\section	confserial	Module configuration

			\htmlonly <hr> \endhtmlonly
			\endcode
			<p>
			In order to use this module, it must be enabled and configured in: \n
				\arg	\b pgx_module_setup_public.h : the main management file for the modules. \n
						In this file there are these configurations  : \n \n
						&nbsp;&nbsp;&nbsp;&nbsp; \ref serialconfenm  \n
						\n \n \n
				\arg	\b pgx_serial_setup_public.h : where are collected all the features of the module. \n
						Here are specified the possible values for the various parameters
						and when they have to be set depending on the chosen mode of operation of the module. \n In this file there are these configurations  : \n \n
						&nbsp;&nbsp;&nbsp;&nbsp; \ref configserialmanual \n
						&nbsp;&nbsp;&nbsp;&nbsp; \ref configserialsemiauto \n
						&nbsp;&nbsp;&nbsp;&nbsp; \ref configserialauto \n
						\n \n \n &nbsp;&nbsp;&nbsp;&nbsp;

			\attention	For software reference, please read the documentation about \b pgx_serial.h. \n
						This is \b not a file defined as \b public and therefore it would not be edited. \n
						We suggest that you edit this file only if necessary and only if you know what you are doing.

			</p>
			\n \n \n


			\subsection	serialconfenm	Module enabling
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGIMX_SERIAL						PGX_ENABLE
				\endcode
					This define enables or disables the module.<br>
				\htmlonly
					It must be:<br>
				\endhtmlonly
					\arg \b PGX_ENABLE : pwm module enabled.
					\arg \b PGX_DISABLE : pwm module disabled.
					\endcode

				\subsubsection	serialmodenref		References
					\li \e File : pgx_module_setup_public.h \n
					\li \e Reference : \ref PGIMX_SERIAL \n

				\htmlonly <br> \endhtmlonly


			\subsection	configserialmanual		Manual mode
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGIMX_SERIAL_BAUDRATE_MODE			PGX_MANUAL

				\endcode
					This define enable the manual mode for the SERIAL module. \n
					They must be: \n
					\arg \b PGX_MANUAL : Manual mode enabled.

				\code
			 		#define PGIMX_SERIAL_BAUDRATE_SPEED			USART_BRGH_LOW

				\endcode
					Refer to the datasheet for the micro-controller chosen. \n
					They must be: \n
					\arg \b USART_BRGH_LOW : Low baud rate.
					\arg \b USART_BRGH_HIGH : High baud rate.

				\code
			 		#define PGIMX_SERIAL_RX_MODE					USART_CONT_RX

				\endcode
					Continuos or single reception. \n
					They must be: \n
					\arg \b USART_SINGLE_RX : Single reception.
					\arg \b USART_CONT_RX : Continuos reception.

				\code
					#define PGIMX_SERIAL_BAUDRATE_REGISTER		25

				\endcode
					Set the registry value of the baud-rate. \n Refer to the datasheet for the micro-controller chosen. \n

				\subsubsection	configserialmanualref		References
					\li \e File : pgx_serial_setup_public.h \n
					\li \e Reference : \ref PGIMX_SERIAL_BAUDRATE_MODE \n
					\li \e Reference : \ref PGIMX_SERIAL_BAUDRATE_SPEED \n
					\li \e Reference : \ref PGIMX_SERIAL_BAUDRATE_REGISTER \n

				\htmlonly <br> \endhtmlonly


 			\subsection	configserialsemiauto		Semi-Automatic mode
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGIMX_SERIAL_BAUDRATE_MODE		PGX_SEMI_AUTOMATIC

				\endcode
					This define enable the manual mode for the SERIAL module. \n
					They must be: \n
					\arg \b PGX_SEMI_AUTOMATIC : Semi-Automatic mode enabled.

				\code
					#define PGIMX_SERIAL_BAUDRATE				2400

				\endcode
					The baudtrate of the serial. \n
					They must be: \n
					\arg \b 300
					\arg \b 1200
					\arg \b 2400
					\arg \b 4800
					\arg \b 9600
					\arg \b 19200
					\arg \b 38400
					\arg \b 57600
					\arg \b 115200

 				\code
					#define PGIMX_SERIAL_BAUDRATE_ACCURACY		1.00

				\endcode
					Percentage baudrate error value. \n It is the reference for the calculation of the automatic configuration. \n

				\code
			 		#define PGIMX_SERIAL_RX_MODE					USART_CONT_RX

				\endcode
					Continuos or single reception. \n
					They must be: \n
					\arg \b USART_SINGLE_RX : Single reception.
					\arg \b USART_CONT_RX : Continuos reception.

 				\subsubsection	configserialsemiautoref		References
					\li \e File : pgx_serial_setup_public.h \n
					\li \e Reference : \ref PGIMX_SERIAL_BAUDRATE_MODE \n
					\li \e Reference : \ref PGIMX_SERIAL_BAUDRATE \n
					\li \e Reference : \ref PGIMX_SERIAL_BAUDRATE_ACCURACY \n

				\htmlonly <br> \endhtmlonly


			\subsection	configserialauto		Automatic mode
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGIMX_SERIAL_BAUDRATE_MODE			PGX_AUTOMATIC

				\endcode
					This define enable the manual mode for the SERIAL module. \n
					They must be: \n
					\arg \b PGX_MANUAL : Manual mode enabled.

 				\code
					#define PGIMX_SERIAL_BAUDRATE_ACCURACY		1.00

				\endcode
					Percentage baudrate error value. \n It is the reference for the calculation of the automatic configuration. \n

				\code
			 		#define PGIMX_SERIAL_RX_MODE					USART_CONT_RX

				\endcode
					Continuos or single reception. \n
					They must be: \n
					\arg \b USART_SINGLE_RX : Single reception.
					\arg \b USART_CONT_RX : Continuos reception.

				\subsubsection	configserialautoref		References
					\li \e File : pgx_serial_setup_public.h \n
					\li \e Reference : \ref PGIMX_SERIAL_BAUDRATE_MODE \n
					\li \e Reference : \ref PGIMX_SERIAL_BAUDRATE_ACCURACY \n



			\htmlonly
				<br><br>
			\endhtmlonly

			\attention	Here is a link to the file: \ref pgx_serial.h \n
						This is not a public file and therefore should not be edited. \n
						We suggest that you edit this file only if necessary and only if you know what you are doing.

			\htmlonly
				<br><br>
			\endhtmlonly


 		\section	serialcsdwun		Functions
			\htmlonly <hr> \endhtmlonly
			After it has been enabled and configured the module you can refer to this set of functions to use it. \n

				\subsection	serialprivfunc	Private functions
					\note By \b "private" we mean a function that should not be used in user code. \n In the documents are marked as \e Deprecated. \n \b PicGIMX internally uses these functions to properly manage the module. \n Of course you are always free to use them if you think they are useful.

					\arg \b pgx_serial_init()
					\arg \b pgx_serial_baudrate_converter() : Converts the value of an index in the corresponding value of the baud-rate.


			\subsection	serialpubfunc	Public functions
				\arg \b pgx_serial_open() : Opens the serial device.
				\arg \b pgx_serial_close() : Closes the serial device.

			\htmlonly
				<br><br>
			\endhtmlonly


		\section	serialexampleuse	A code example
			\htmlonly <hr> \endhtmlonly
			\endhtmlonly

			Here is a simple example of how to use the module in your code.
			\warning	In order to compile this example, the module must be enabled and properly configured.
			\note 		This example use the Delay module also.

			\code
				...
				pgx_serial_open();
				...
				pgx_serial_close();
				...
			\endcode

			\htmlonly <br><br> \endhtmlonly


 	\section	serialinterrupthowto	Using this module with interrupts
		\endhtmlonly

		If the interrupt handling is enable is possible, through the interrupt signal \ref PGX_EVENT_SET_USARTRC and \ref PGX_EVENT_SET_USARTTX, have an interrupt at every char received or trasmitted. \n
		If using the \b Automatic \b Interrupts \b Handler pgx_event_auto_handler() your associated callback will be called at each event. \n \n

		\b References : \n
			Interrups configuration :\ref iterruptconf \n
			Internal interrupts configuration : \ref interdefinesintern \n
			Callback configuration : \ref interruptcallbackhowto \n

		\htmlonly <br><br> \endhtmlonly

 */


 