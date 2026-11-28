//
// pgx_amg88xx.h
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

/*!		\file			pgx_amg88xx.h
		\version		0.6-0
		\date			2002 - 2018
		\brief			Infrared Array Sensor - Grid-EYE
		\details		
		\author			Danilo Zannoni (AsYntote)
		\author			Corrado Tumiati (SkyMatrix)
		\copyright		Released under the terms of the GNU General Public License v2<BR>
						[ http://gkript.org/gk_gpl_v2.php ]
		\attention		This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_AMG88XX_H_
	#define _PGIMX_AMG88XX_H_

	#if ( PGIMX_AMG88XX == PGX_ENABLE )
		
		//---[ Error ]---
		#define	PGX_AMG88XX_ERROR_GENERAL_REGISTER_MODE							10		//!< The return value indicates an error on writing mode register
		#define	PGX_AMG88XX_ERROR_DEVICE1_REGISTER_SET_NORMAL_MODE				11		//!< The return value indicates an error on writing device #1 mode register
		#define	PGX_AMG88XX_ERROR_DEVICE2_REGISTER_SET_NORMAL_MODE				12		//!< The return value indicates an error on writing device #2 mode register
		#define	PGX_AMG88XX_ERROR_GENERAL_REGISTER_RESET							13		//!< The return value indicates an error on writing reset register
		#define	PGX_AMG88XX_ERROR_DEVICE1_REGISTER_RESET							14		//!< The return value indicates an error on writing device #1 reset register
		#define	PGX_AMG88XX_ERROR_DEVICE2_REGISTER_RESET							15		//!< The return value indicates an error on writing device #2 reset register
		#define	PGX_AMG88XX_ERROR_GENERAL_REGISTER_FRAMERATE						16		//!< The return value indicates an error on writing framerate register
		#define	PGX_AMG88XX_ERROR_DEVICE1_REGISTER_FRAMERATE						17		//!< The return value indicates an error on writing device #1 framerate register
		#define	PGX_AMG88XX_ERROR_DEVICE2_REGISTER_FRAMERATE						18		//!< The return value indicates an error on writing device #2 framerate register
		#define	PGX_AMG88XX_ERROR_GENERAL_REGISTER_INTERRUPT_MODE				19		//!< The return value indicates an error on writing interrupt register
		#define	PGX_AMG88XX_ERROR_DEVICE1_REGISTER_INTERRUPT_MODE				20		//!< The return value indicates an error on writing device #1 interrupt register
		#define	PGX_AMG88XX_ERROR_DEVICE2_REGISTER_INTERRUPT_MODE				21		//!< The return value indicates an error on writing device #2 interrupt register
		#define	PGX_AMG88XX_ERROR_GENERAL_REGISTER_INTERRUPT_ENABLE				22		//!< The return value indicates an error on writing interrupt register
		#define	PGX_AMG88XX_ERROR_DEVICE1_REGISTER_INTERRUPT_ENABLE				23		//!< The return value indicates an error on writing device #1 interrupt register
		#define	PGX_AMG88XX_ERROR_DEVICE2_REGISTER_INTERRUPT_ENABLE				24		//!< The return value indicates an error on writing device #2 interrupt register
		#define	PGX_AMG88XX_ERROR_DEVICE1_REGISTER_INTERRUPT_DISABLE				25		//!< The return value indicates an error on writing device #1 interrupt register
		#define	PGX_AMG88XX_ERROR_DEVICE2_REGISTER_INTERRUPT_DISABLE				26		//!< The return value indicates an error on writing device #2 interrupt register
		#define	PGX_AMG88XX_ERROR_STATUS_WRONG_FLAG								27		//!< The return value indicates an error on flag parameter of status register
		#define	PGX_AMG88XX_ERROR_STATUS_READ									28		//!< The return value indicates an error on reading status register
		#define	PGX_AMG88XX_ERROR_STATUS_WRITE									29		//!< The return value indicates an error on writing status register
		#define	PGX_AMG88XX_ERROR_AVERAGE_SET									30		//!< The return value indicates an error on writing average register
		#define	PGX_AMG88XX_ERROR_INTERRUPT_LEVEL_SET_LOW						31		//!< The return value indicates an error on writing interrupt level register low
		#define	PGX_AMG88XX_ERROR_INTERRUPT_LEVEL_SET_HIGH						32		//!< The return value indicates an error on writing interrupt level register high
		#define	PGX_AMG88XX_ERROR_INTERRUPT_LEVEL_REGISTER_WRONG					33		//!< The return value indicates an error on select interrupt level register
		#define	PGX_AMG88XX_ERROR_INTERRUPT_PIXEL_SET_FAILED						34		//!< The return value indicates an error on set pixel interrupt table register
		#define	PGX_AMG88XX_ERROR_MAP_READ_LOW_BYTE_FAILED						35		//!< The return value indicates an error on read low byte in map registers
		#define	PGX_AMG88XX_ERROR_MAP_READ_HIGH_BYTE_FAILED						36		//!< The return value indicates an error on read high byte in map registers
		//---[ End Error ]---
		
		//---[ Register ]---
		// Mode ( Power Control )
		#define	PGX_AMG88XX_REGISTER_POWER_CONTROL_ADDRESS						0x00
		#define PGX_AMG88XX_REGISTER_POWER_CONTROL_MODE_NORMAL					0x00
		#define PGX_AMG88XX_REGISTER_POWER_CONTROL_MODE_SLEEP					0x10
		#define PGX_AMG88XX_REGISTER_POWER_CONTROL_MODE_STBY_60					0x20
		#define PGX_AMG88XX_REGISTER_POWER_CONTROL_MODE_STBY_10					0x21
		// Reset
		#define	PGX_AMG88XX_REGISTER_RESET_ADDRESS								0x01
		#define PGX_AMG88XX_REGISTER_RESET_VALUE_FLAG							0x30
		#define PGX_AMG88XX_REGISTER_RESET_VALUE_INITIAL							0x3F
		// FrameRate
		#define	PGX_AMG88XX_REGISTER_FRAMERATE_ADDRESS							0x02
		#define	PGX_AMG88XX_REGISTER_FRAMERATE_1FPS								0x01
		#define	PGX_AMG88XX_REGISTER_FRAMERATE_10FPS								0x00
		// Interrupt
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_ADDRESS							0x03
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_MODE_ABSOLUTE						0x01
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_MODE_DIFFERENCE					0x00
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_ENABLE							0x01
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_DISABLE							0x00	// Hi-Z !!!
		// Status
		#define	PGX_AMG88XX_REGISTER_STATUS_ADDRESS								0x04
		#define	PGX_AMG88XX_REGISTER_STATUS_ADDRESS_CLEAR						0x05
		#define	PGX_AMG88XX_REGISTER_STATUS_GLOBAL								0x0E	//flag & mask ( 0000.1110 )
		#define	PGX_AMG88XX_REGISTER_STATUS_THERMISTOR							0x08	//flag & mask ( 0000.1000 )
		#define	PGX_AMG88XX_REGISTER_STATUS_TEMPERATURE							0x04	//flag & mask ( 0000.0100 )
		#define	PGX_AMG88XX_REGISTER_STATUS_INTERRUPT							0x02	//flag & mask ( 0000.0010 )
		// Average
		#define	PGX_AMG88XX_REGISTER_AVERAGE_ADDRESS								0x07
		#define	PGX_AMG88XX_REGISTER_AVERAGE_ENABLE								0x20
		#define	PGX_AMG88XX_REGISTER_AVERAGE_DISABLE								0x00
		// Interrupt Level
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_UPPER_L				0x08	//bit [ 7:0]
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_UPPER_H				0x09	//bit [11:8]
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_LOWER_L				0x0A	//bit [ 7:0]	
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_LOWER_H				0x0B	//bit [11:8]
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_HYSTERESIS_L		0x0C	//bit [ 7:0]
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_HYSTERESIS_H		0x0D	//bit [11:8]
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_SELECT_LIMIT_LOWER			1
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_SELECT_LIMIT_UPPER			2
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_SELECT_LIMIT_HYSTERESIS		3
		// Interrupt Table
		#define	PGX_AMG88XX_REGISTER_INTERRUPT_TABLE_ADDRESS_INT0				0x10	//following up to INT7[0x17]
		//	Temperature	( Not yet implemented )
		//	Map
		#define	PGX_AMG88XX_REGISTER_MAP_ADDRESS_T01L							0x80	//following up to T64H[0xFF]
		#define	PGX_AMG88XX_REGISTER_MAP_SIZE									128		//64[px] x 2[Byte-L/Byte-H]
		#define	PGX_AMG88XX_MAP_SIZE												64		//64[px]
		//---[ End Register ]---

		//---[ Prototype ]---
		_pgx_Uint8	pgx_amg88xx_init							( void );
		_pgx_Uint8	pgx_amg88xx_reset						( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue );
		_pgx_Uint8	pgx_amg88xx_mode							( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue );
		_pgx_Uint8	pgx_amg88xx_framerate					( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue );
		_pgx_Uint8	pgx_amg88xx_interrupt_mode				( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue );
		_pgx_Uint8	pgx_amg88xx_interrupt_enable				( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue );
		_pgx_Uint8	pgx_amg88xx_interrupt_hardware_check		( _pgx_Uint8 DeviceAddress );
		_pgx_Uint8	pgx_amg88xx_status_check					( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue );
		_pgx_Uint8	pgx_amg88xx_status_clear					( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue );
		_pgx_Uint8	pgx_amg88xx_average						( _pgx_Uint8 DeviceAddress , _pgx_Uint8 Flag );			//PGX_ON || PGX_OFF
		_pgx_Uint8	pgx_amg88xx_interrupt_level				( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterSelect , _pgx_Uint16 RegisterValue );
		_pgx_Uint8	pgx_amg88xx_interrupt_pixel_set			( _pgx_Uint8 DeviceAddress , _pgx_Uint8 Position_X , _pgx_Uint8 Position_Y ); //X=Y={0-7}
		_pgx_Uint8	pgx_amg88xx_pixel_map_read				( _pgx_Uint8 DeviceAddress , _pgx_Uint16 * PixelMap );
		//---[ End Prototype ]---
			
	#endif
#endif /* _PGIMX_AMG88XX_H_ */


