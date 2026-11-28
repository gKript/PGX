//
// pgx_i2c.h
//
// PicGim  -  Generic Information Manager for Pic 18 / 24 family uControllers 
// Version 0.6-x
// AsYntote - SkyMatrix
//
/*#############################################################################

	Copyright (C) 2002 - 2018 
	Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	This file is part of PicGim library.

	PicGim is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.

	PicGim is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with picGim; if not, write to the Free Software
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

#############################################################################*/

/*!		\file			pgx_i2c.h
		\version		0.6-0
		\date			2002 - 2018
		\brief			Inter Integrated Circuit support
		\details		
		\author			Danilo Zannoni (AsYntote)
		\author			Corrado Tumiati (SkyMatrix)
		\copyright		Released under the terms of the GNU General Public License v2<BR>
						[ http://gkript.org/gk_gpl_v2.php ]
		\attention		This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_I2C_H_
	#define _PGIMX_I2C_H_

	#if ( PGIMX_I2C == PGX_ENABLE )
	
		//---[ Error ]---
		#define	PGX_I2C_ERROR							-1			//!< The return value indicates a general ERROR.
		#define	PGX_I2C_ERROR_OPEN_FAILED				10			//!< The return value indicates a failure on opening i2c port.
		#define	PGX_I2C_ERROR_OPEN_ALREADY				11			//!< The return value indicates that the I2C port is already open.
		#define	PGX_I2C_ERROR_CLOSE_FAILED				12			//!< The return value indicates a failure on closing i2c port.
		#define	PGX_I2C_ERROR_CLOSE_ALREADY				13			//!< The return value indicates that the I2C port is already closed.
		#define	PGX_I2C_ERROR_WRITE_DEVICE_ADDRESS_WR	21			//!< The return value indicates a failure on sending device address in write mode to the device
		#define	PGX_I2C_ERROR_WRITE_DEVICE_ADDRESS_RD	22			//!< The return value indicates a failure on sending device address in read mode to the device
		#define	PGX_I2C_ERROR_WRITE_REGISTER_ADDRESS		23			//!< The return value indicates a failure on sending register address to the device
		#define	PGX_I2C_ERROR_WRITE_DATA_BYTE			24			//!< The return value indicates a failure on sending data byte to the device
		#define	PGX_I2C_ERROR_WRITE_DATA_BUFFER			25			//!< The return value indicates a failure on sending data buffer to the device
		//---[ End Error ]---

		//---[ Port ]---
		#define	PGX_I2C_0								0			//!< Port I2C 0 selection
		#define	PGX_I2C_1								1			//!< Port I2C 1 selection
		//---[ End Port ]---
		
		//---[ Mode ]---
		#define	PGX_I2C_MODE_MASTER						MASTER		//!< Operating mode as master.
//		#define	PGX_I2C_MODE_SLAVE_7						SLAVE_7		//!< Operating mode as slave with #7bit device addressing.
//		#define	PGX_I2C_MODE_SLAVE_10					SLAVE_10	//!< Operating mode as slave with #10bit device addressing.
		//---[ End Mode ]---
		
		//---[ Speed ]---
		#define	PGX_I2C_SPEED_100K						SLEW_OFF	//!< Slew rate disabled for 100 kHz mode.
		#define	PGX_I2C_SPEED_400K						SLEW_ON		//!< Slew rate enabled for 400 kHz mode.
		//---[ End Speed ]---
		
		//---[ Prototype ]---
		void		pgx_i2c_init							( void );
		_pgx_Uint8	pgx_i2c_open							( _pgx_Uint8 Port_Number , _pgx_Uint8 Mode , _pgx_Uint8 Speed );
		_pgx_Uint8	pgx_i2c_reopen						( _pgx_Uint8 Port_Number , _pgx_Uint8 Mode , _pgx_Uint8 Speed );
		_pgx_Uint8	pgx_i2c_close						( _pgx_Uint8 Port_Number );
		
		/*!
		 *  \brief This function returns the register value if the ReadData pointer is NULL,
		 *  \brief otherwise it fills the pointed buffer and returns PGX_OK.
		 */
		_pgx_Uint8	pgx_i2c_read_register				( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterAddress , _pgx_Uint8 * ReadData , _pgx_Uint8 Length );

		/*!
		 *  \brief If the WriteData pointer is NULL, this function writes WriteByte into the register and returns PGX_OK,
		 *  \brief otherwise it fills the registers sequentially with Length bytes pointed to by WriteData and returns PGX_OK.
		 *	\brief If buffer pointer is used, the value of WriteByte is not taken into account.
		 */
		_pgx_Uint8	pgx_i2c_write_register				( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterAddress , _pgx_Uint8 WriteByte , _pgx_Uint8 * WriteData , _pgx_Uint8 Length );
		//---[ End Prototype ]---
	
	#endif
#endif /* _PGIMX_I2C_H_ */
	

	