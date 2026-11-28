/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_ftoa.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.6
	Current version :		0.6-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_ftoa.c

	START LICENSE	GPL	V3.0

		PicGIMX is a "modular library from scratch".
		PicGIMX is developed to work with PIC18F (R) MCU family only.

		Copyright (C) 2016  gKript.org - We.PIC project - <http://www.gkript.org>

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
		\file		pgx_ftoa.h
		\version	0.5-0
		\date		2002 - 2016
		\brief		To convert a float to string.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_FTOA_H
	#define	_PGIMX_FTOA_H
	#if ( PGIMX_FTOA == PGX_ENABLE )
		
		//---[ Define ]---
		//	None.
		//---[ END Define ]---		

		//---[ Prototypes FtoA ]---
		extern	char		pgx_ftoa_internal_buffer[ ];					//!< String with float value converted in char
		
		/*!
			\brief			Converts a float to string, managing the sign.
			
			\return			It returns a pointer to an internal buffer containing the string.												
		*/		
		char *	pgx_ftoa( _pgx_float pgx_ftoa_value, _pgx_Uint8 pgx_ftoa_trunc_decimal_digits );
		//---[ END Prototypes FtoA ]---
	#endif
#endif	/* _PGIMX_FTOA_H */

/*!	
	\page 		SWG_float			Float to Ascii
		
		\tableofcontents
		
		\n \n
		\image html	ftoa.png
		\n \n
		
		This module converts a float in a character string, managing the sign. \n
		In the public configuration file \ref pgx_module_setup_public.h are specified clearly \n
		the possible values for the various parameters. \n
		For software reference please read the documentation in \ref pgx_ftoa.h
		
		\attention	Here is a link to the file: \ref pgx_ftoa.h \n
					This is not a public file and therefore should not be edited. \n 
					We suggest that you edit this file only if necessary and only if you know what you are doing. \n \n
					
		\note		The module is not able to handle float expressed in the format "E+000".

		\htmlonly <BR><BR><BR> \endhtmlonly

		\section	ftoaconf	Module configuration

			\htmlonly <hr> \endhtmlonly
			\endcode
			<p>
			In order to use this module, it must be enabled and configured in: \n
				\arg \b pgx_module_setup_public.h : the main management file for the modules that must be included in the project. \n
					In this file there are these configurations  : \n \n
					&nbsp;&nbsp;&nbsp;&nbsp; \ref fewtimerconfenm  \n
					\n \n \n

			\attention	For software reference, please read the documentation about \b pgx_ftoa.h . \n
						This is \b not a file defined as \b public and therefore it would not be edited. \n
						We suggest that you edit this file only if necessary and only if you know what you are doing.
			</p>

  			\n \n \n

		\subsection	ftoaen		Module enabling
			\htmlonly <hr> \endhtmlonly
			\code
				#define PGIMX_FTOA							PGX_ENABLE
			\endcode
				This define enables or disables the module.<br>
			\htmlonly
				It must be:<br>
			\endhtmlonly
				\arg \b PGX_ENABLE : FtoA module enabled.
				\arg \b PGX_DISABLE : FtoA module disabled.
				\endcode

			\subsubsection	ftoaenref		References
				\li \e File : pgx_module_setup_public.h \n
				\li \e Reference : \ref PGIMX_FTOA \n
				
		\subsection	ftoapar		Module parameter
			\htmlonly <hr> \endhtmlonly
			\code
				#define PGX_FTOA_PRINT_SIGN_PLUS					PGX_NO
			\endcode
				 For positive float number, with this #define it is possible to choose whether print or not a plus sign in front of the string.<BR>
			\htmlonly
				It must be:<br>
			\endhtmlonly
				\arg \b PGX_YES : Print plus sign.
				\arg \b PGX_NO : Does not print plus sign.
				\endcode
			
			\code
				#define PGX_FTOA_PRINT_SIGN_MINUS				PGX_YES
			\endcode
				For positive float number, with this #define it is possible to choose whether print or not a minus sign in front of the string.<BR>
			\htmlonly
				It must be:<br>
			\endhtmlonly
				\arg \b PGX_YES : Print minus sign.
				\arg \b PGX_NO : Does not print minus sign.
				\endcode
				
			\subsubsection	ftoaconvref		References
				\li \e File : pgx_module_setup_public.h \n
				\li \e Reference : \ref PGIMX_FTOA \n

		\section	ftoaexampleuse	A code example
			\htmlonly <hr> \endhtmlonly
			\endcode
	 
			Here is a simple example of how to use the module in the user code.
			\warning	In order to compile this example, the module must be enabled and properly configured.

			\code
				...
				
				pgx_ftoa( -1.234567, 3 ); //Returns a pointer to string: "-1.234"
				
				...
			\endcode

		\htmlonly <br><br> \endhtmlonly
*/


