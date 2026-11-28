/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_spi.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_spi.c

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
		\file		pgx_spi.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		The SPI module for PicGIMX.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_SPI_H_
	#define _PGIMX_SPI_H_

	#if	( PGIMX_SPI == PGX_ENABLE )
	
		#define	PGX_SPI_ALREADY_OPEN				10					//!<	The return value indicates that the SPI port is already open.
		#define	PGX_SPI_ALREADY_CLOSE			11					//!<	The return value indicates that the SPI port is already closed.
		#define	PGX_SPI_ERROR					-1					//!<	The return value indicates a general ERROR.
	
		#define	PGX_SPI_0						0					//!<	Port SPI 0 selection
		#define	PGX_SPI_1						1					//!<	Port SPI 1 selection
		#define	PGX_SPI_2						2					//!<	Port SPI 2 selection
		
		#define	PGX_SPI_MASTER_FOSC_4			SPI_FOSC_4			//!<	System clock divided by 4.
		#define	PGX_SPI_MASTER_FOSC_16			SPI_FOSC_16			//!<	System clock divided by 16.
		#define	PGX_SPI_MASTER_FOSC_64			SPI_FOSC_64			//!<	System clock divided by 64.
		#define	PGX_SPI_MASTER_FOSC_TMR2			SPI_FOSC_TMR2		//!<	System clock from TMR2.
		#define	PGX_SPI_SLAVE_SS_ENABLE			SLV_SSON			//!<	Slave select pin enable.
		#define	PGX_SPI_SLAVE_SS_DISABLE			SLV_SSOFF			//!<	Slave select pin disable
		
		/*!
			\brief	This function opens an SPI port.
			\param	portnumber		Indicates which SPI port you want to open. \n Possible values : \n
						\b PGX_SPI_0 : Port SPI 0 selection \n
						\b PGX_SPI_1 : Port SPI 1 selection \n 
			\param	sync_mode		Indicates if the SPI port must be configured as MASTER or SLAVE. \n
						If MASTER indicates which FOSC. \n
						If SLAVE indicates whether the SS pin enabled or not. \n 
						Possible values : \n
						\b PGX_SPI_MASTER_FOSC_4 : System clock divided by 4. \n
						\b PGX_SPI_MASTER_FOSC_16 : System clock divided by 16. \n
						\b PGX_SPI_MASTER_FOSC_64 : System clock divided by 64. \n
						\b PGX_SPI_MASTER_FOSC_TMR2 : System clock from TMR2. \n
						\b PGX_SPI_SLAVE_SS_ENABLE : Slave select pin enable. \n
						\b PGX_SPI_SLAVE_SS_DISABLE : Slave select pin disable \n
			\param	bus_mode		Settings for SPI bus mode. This function use the DEFINE of the standard C18 library. \n Possible values : \n
						\b MODE_00 : Setting for SPI bus mode 0,0 ( idle low , shift on rising edge ) \n
						\b MODE_01 : Setting for SPI bus mode 0,1 ( idle low , shift on falling edge ) \n
						\b MODE_10 : Setting for SPI bus mode 1,0 ( idle HIGH , shift on falling edge ) \n
						\b MODE_11 : Setting for SPI bus mode 1,1 ( idle HIGH , shift on rising edge ) \n
			\param	smp_phase		Settings for SPI smp phase. This function use the DEFINE of the standard C18 library. \n Possible values : \n
						\b SMPEND : Input data sample at the end of data out. \n
						\b SMPMID : Input data sample at the middle of data out. \n
                        \warning  As \e portnumber \b PGX_SPI_1 is available only for \b P18F97J60
			\test	This function set the error status if the \ref SWG_error is enabled . \n \n
						\b PGX_OK : Everything is ok. \n
						\b PGX_SPI_ALREADY_OPEN : The return value indicates that the SPI port is already open. \n
						\b PGX_SPI_ERROR : The return value indicates an ERROR in configuration. \n
		*/
		void	pgx_spi_open					( _pgx_Uint8 portnumber , _pgx_Uint8 sync_mode, _pgx_Uint8 bus_mode, _pgx_Uint8 smp_phase );

		/*!
			\brief	This function is useful for changing settings on the fly for an SPI port already open.
			\param	portnumber		Indicates which SPI port you want to open. \n Possible values : \n
						\b PGX_SPI_0 : Port SPI 0 selection \n
						\b PGX_SPI_1 : Port SPI 1 selection \n
						\b PGX_SPI_2 : Port SPI 2 selection \n
			\param	sync_mode		Indicates if the SPI port must be configured as MASTER or SLAVE. \n
						If MASTER indicates which FOSC. \n
						If SLAVE indicates whether the SS pin enabled or not. \n 
						Possible values : \n
						\b PGX_SPI_MASTER_FOSC_4 : System clock divided by 4. \n
						\b PGX_SPI_MASTER_FOSC_16 : System clock divided by 16. \n
						\b PGX_SPI_MASTER_FOSC_64 : System clock divided by 64. \n
						\b PGX_SPI_MASTER_FOSC_TMR2 : System clock from TMR2. \n
						\b PGX_SPI_SLAVE_SS_ENABLE : Slave select pin enable. \n
						\b PGX_SPI_SLAVE_SS_DISABLE : Slave select pin disable \n
			\param	bus_mode		Settings for SPI bus mode. This function use the DEFINE of the standard C18 library. \n Possible values : \n
						\b MODE_00 : Setting for SPI bus mode 0,0 ( idle low , shift on rising edge ) \n
						\b MODE_01 : Setting for SPI bus mode 0,1 ( idle low , shift on falling edge ) \n
						\b MODE_10 : Setting for SPI bus mode 1,0 ( idle HIGH , shift on falling edge ) \n
						\b MODE_11 : Setting for SPI bus mode 1,1 ( idle HIGH , shift on rising edge ) \n
			\param	smp_phase		Settings for SPI smp phase. This function use the DEFINE of the standard C18 library. \n Possible values : \n
						\b SMPEND : Input data sample at the end of data out. \n
						\b SMPMID : Input data sample at the middle of data out. \n
			\test	This function set the error status if the \ref SWG_error is enabled . \n \n
						\b PGX_OK : Everything is ok. \n
						\b PGX_SPI_ERROR : The return value indicates a general ERROR. \n
		*/
		void	pgx_spi_reopen				( _pgx_Uint8 portnumber , _pgx_Uint8 sync_mode, _pgx_Uint8 bus_mode, _pgx_Uint8 smp_phase );
		
		/*!
			\brief	This function closes a previously opened SPI port.
			\param	portnumber		Indicates which SPI port you want to open. \n Possible values : \n
						\b PGX_SPI_0 : Port SPI 0 selection \n
						\b PGX_SPI_1 : Port SPI 1 selection \n
						\b PGX_SPI_2 : Port SPI 2 selection \n
			\test	This function set the error status if the \ref SWG_error is enabled . \n \n
						\b PGX_OK : Everything is ok. \n
						\b PGX_SPI_ALREADY_CLOSE : The return value indicates that the SPI port is already close. \n
						\b PGX_SPI_ERROR : The return value indicates a general ERROR. \n
		*/
		void	pgx_spi_close				( _pgx_Uint8 portnumber );

	#endif

#endif /* _PGIMX_SPI_H_ */



/*!	\page 		HWI_spi			SPI [Serial Protocol Interface]
	
		\tableofcontents

		\image html	spi.png
	
		\b PicGIMX with the \b SPI module means a wrapping to the \b C18 \b standard \b library. \n
		\b PicGIMX only provides a more simple and intuitive function of \b OpenSPI the standard library. \n
		The \b CloseSPI was added only for consistency in controls. \n
		
		\note	This module has no initialization function and therefore does not set any default.
	
		\n \n

		\section	spiconf		Module configuration

			\htmlonly <hr> \endhtmlonly
			\endcode
			<p>
			In order to use this module, it must be enabled in: \n
				\arg \b pgx_module_setup_public.h : the main management file for the modules that must be edited to enable only the required modules for your project. \n In this file there are these configurations  : \n \n
					&nbsp;&nbsp;&nbsp;&nbsp; \ref spiconfen  
					
					&nbsp; \n 

				\attention	Here is a link to the file: \ref pgx_spi.h \n
							This is not a public file and therefore should not be edited. \n
							We suggest that you edit this file only if necessary and only if you know what you are doing. \n
			</p>
			\n \n \n

			\subsection	spiconfen		Module enabling
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGIMX_SPI							PGX_DISABLE
				\endcode
					This define enables or disables the module.<br>
				\htmlonly
					It must be:<br>
				\endhtmlonly
					\arg \b PGX_ENABLE : Interrupts module enabled.
					\arg \b PGX_DISABLE : Interrupts module disabled.
					\endcode
					
				\subsubsection	spimodenref		References
					\li \e File : pgx_module_setup_public.h \n
					\li \e Reference : \ref PGIMX_SPI \n
				
		\section	spicsdwun		Functions
			\htmlonly <hr> \endhtmlonly
			After it has been enabled and configured the module you can refer to this set of functions to use it. \n \n

			\subsection	spiprivfunc	Private functions
				\endhtmlcode

				This module has not any private function.

			\htmlonly <br> \endhtmlonly

			\subsection	spipubfunc	Public functions
				\endcode
				
				\arg \b pgx_spi_open() : This function opens an SPI port.
				\arg \b pgx_spi_reopen() : This function is useful for changing settings on the fly for an SPI port already open.
				\arg \b pgx_spi_close() : This function closes a previously opened SPI port.

				\endcode
				
			\htmlonly <br> \endhtmlonly
			


	\section	spiexampleuse	A code example
	
	Here is a simple example of how to use the module in your code. 
	\warning	In order to compile this example, the module must be enabled and properly configured.
	
	\code
		...
		
		if ( pgx_spi_open( PGX_SPI_0 , PGX_SPI_MASTER_FOSC_64 , MODE_00 , SMPEND ) == PGX_OK ) {
			putsSPI( data );
			pgx_spi_reopen( PGX_SPI_0 , PGX_SPI_MASTER_FOSC_4 , MODE_00 , SMPEND );	//Changed FOSC to 4
			putsSPI( data );
		}
		pgx_spi_close( PGX_SPI_0 );		// the control on SSPCON1bits.SSPEN is inside this function.
		
		...
	\endcode

	\htmlonly <br><br> \endhtmlonly

*/


