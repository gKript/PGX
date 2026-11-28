/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_ee.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_ee.c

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
		\file		pgx_ee.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		The module to easily handle the internal EEprom.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_EE_H_
	#define _PGIMX_EE_H_

	#if ( PGIMX_EE == PGX_ENABLE )

		/*!
		 *  \brief 			This function properly initializes the registers for reading from and writing to the internal EEPROM.
			\return			Nothing.
		 *	\attention		Internal use only !
		 *	\deprecated	Do not call directly. Already called in pgx_initialize().
		 */
		void	pgx_ee_init( void );
		
		#if ( PGX_EE_WRITE == PGX_INCLUDE )
			/*!
			 * \brief	This function writes a byte to the internal EEPROM of the MCU
			 * \param	[in] ee_data The byte to write in EEPROM
			 * \param	[in] ee_addy The EEPROM address where to write the byte
				\return	This function performs the \b writing \b verification. If the test is successful returns \b PGX_OK otherwise it returns \b PGX_NOK.
			 */
			 _pgx_Uint8 pgx_ee_write( _pgx_Uint8 ee_data , _pgx_Uint16 ee_addy );
		#endif

		#if ( PGX_EE_READ == PGX_INCLUDE )		
			/*!
			 *  \brief 		This function reads a byte from the internal EEPROM of the MCU
			 *  \param 	[in] ee_addy The EEPROM address where to read the byte
			 *  \return 	The read byte.
			 */
			char pgx_ee_read( _pgx_Uint16 ee_addy );
		#endif

		#if ( PGX_EE_WRITE_BUFFER == PGX_INCLUDE )
			/*!
			 *  \brief 		This function writes a buffer to the internal EEPROM of the MCU
			 *  \param 	[in] ee_addy The address at which the buffer will be written
			 *  \param 	[in] buffer The buffer to write
			 *  \param 	[in] buflen The buffer lenght
				\return		Nothing.
			 */ 
			void	pgx_ee_write_buffer( _pgx_Uint16 ee_addy , char * buffer , _pgx_Uint16 buflen );
		#endif
		
		#if ( PGX_EE_READ_BUFFER == PGX_INCLUDE )
			/*!
			 *  \brief 		This function reads a buffer from the internal EEPROM of the MCU
			 *  \param	[in] ee_addy The address at which the buffer will be read
			 *  \param 	[out] buffer The buffer to read
			 *  \param 	[in] buflen The buffer lenght
				\return		Nothing.
			 */
			void	pgx_ee_read_buffer( _pgx_Uint16 ee_addy , char * buffer , _pgx_Uint16 buflen );
		#endif
	#endif
#endif
		
/*!
	\page	HWI_ee		Internal EEPROM

		\tableofcontents


		This module makes use of the \b PIC \b internal \b eeprom really simple. \n
		Sometimes it can be useful to be able to save the state of some bits or special configurations then resume on the next boot.

		\n \n

		\section	ieeconf		Module configuration

			\htmlonly <hr> \endhtmlonly
			\endcode
			<p>
			In order to use this module, it must be enabled in: \n
				\arg \b pgx_module_setup_public.h : the main management file for the modules that must be edited to enable only the required modules for your project. \n In this file there are these configurations  : \n \n
					&nbsp;&nbsp;&nbsp;&nbsp; \ref ieeerruptconfen  \n
					
					&nbsp; \n \n \n

				\attention	Here is a link to the file: \ref pgx_ee.h \n
							This is not a public file and therefore should not be edited. \n 
							We suggest to edit the file only if absolutely necessary.
			</p>
			\n \n \n

			\subsection	ieeerruptconfen		Module enabling
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGIMX_EE							PGX_DISABLE
				\endcode
					This define enables or disables the module.<br>
				\htmlonly
					It must be:<br>
				\endhtmlonly
					\arg \b PGX_ENABLE : Interrupts module enabled.
					\arg \b PGX_DISABLE : Interrupts module disabled.
					\endcode
					
				\subsubsection	ieemodenref		References
					\li \e File : pgx_module_setup_public.h \n
					\li \e Reference : \ref PGIMX_EE \n
				
		\section	ieecsdwun		Functions
			\htmlonly <hr> \endhtmlonly
			After it has been enabled and configured the module you can refer to this set of functions to use it. \n

			\htmlonly <br><br> \endhtmlonly

			\subsection	ieeprivfunc	Private functions
				\note By \b "private" we mean a function that should not be used in user code. \n In this documentation the private functions are marked as \e Deprecated. \n \b PicGIMX internally uses these functions to properly manage the module. \n Of course you are always free to use them if you think they are useful.

				\arg \b pgx_ee_init() : This is the initialization function of AD handler module.

				\htmlonly <br><br> \endhtmlonly
				
			\subsection	ieepubfunc	Public functions
				\endcode
				
				\arg \b pgx_ee_write() : This is the function to set the main parameters of the module. 
				\arg \b pgx_ee_read() : When this function is called the acquisition is carried out. 
				\arg \b pgx_ee_write_buffer() : This function returns the value of the last acquisition made.
				\arg \b pgx_ee_read_buffer() : This function acquires with [n] averages.
				
				\endcode
				
			\htmlonly <br><br> \endhtmlonly
			


	\section	ieeexampleuse	A code example
		\endhtmlonly
		
		Here is a simple example of how to use the module in your code. 
		\warning	In order to compile this example, the module must be enabled and properly configured.
		
		\code
			...
			
			outcome = pgx_ee_write( status , 0x0004 );
			if ( outcome == PGX_OK ) {
				pgx_ee_read_buffer( 0x0100 , buffer , 25 );
			}
			
			...
		\endcode

		\htmlonly <br><br> \endhtmlonly

*/


