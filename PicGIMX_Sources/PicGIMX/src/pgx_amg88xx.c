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
		\attention		This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#include "pgx.h"

#if ( ( PGIMX_AMG88XX == PGX_ENABLE ) && ( ( PGIMX_AMG88XX_DEVICE_01_ENABLE == PGX_YES ) || ( PGIMX_AMG88XX_DEVICE_02_ENABLE == PGX_YES ) ) )

	#if ( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> AMG88XX >>> This file is compiling.
	#endif
	
	//---[ Init ]---
	_pgx_Uint8 pgx_amg88xx_init( void ) {
		//--------------------------------------------------
		#if( ( PGIMX_AMG88XX_DEVICE_01_ENABLE == PGX_YES ) && ( PGX_AMG88XX_IRQ_DEVICE1 != PGX_MISSING ) )
			PGX_AMG88XX_IRQ_DEVICE1_TRIS = PGX_IN;
		#endif
		#if( ( PGIMX_AMG88XX_DEVICE_02_ENABLE == PGX_YES ) && ( PGX_AMG88XX_IRQ_DEVICE2 != PGX_MISSING ) )
			PGX_AMG88XX_IRQ_DEVICE2_TRIS = PGX_IN;
		#endif
		//Set NORMAL mode
		#if ( PGIMX_AMG88XX_DEVICE_01_ENABLE == PGX_ENABLE )
			if ( pgx_amg88xx_mode( PGIMX_AMG88XX_ADDRESS_01 , PGX_AMG88XX_REGISTER_POWER_CONTROL_MODE_NORMAL ) == PGX_NOK ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_DEVICE1_REGISTER_SET_NORMAL_MODE , PGX_ERROR_ERROR );
				#endif
				return ( PGX_NOK );
			}
		#endif
		#if ( PGIMX_AMG88XX_DEVICE_02_ENABLE == PGX_ENABLE )
			if ( pgx_amg88xx_mode( PGIMX_AMG88XX_ADDRESS_02 , PGX_AMG88XX_REGISTER_POWER_CONTROL_MODE_NORMAL ) == PGX_NOK ) {
						#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_DEVICE2_REGISTER_SET_NORMAL_MODE , PGX_ERROR_ERROR );
				#endif
				return ( PGX_NOK );
			}
		#endif
		//Reset to activate normal mode
		#if ( PGIMX_AMG88XX_DEVICE_01_ENABLE == PGX_ENABLE )
			if ( pgx_amg88xx_reset( PGIMX_AMG88XX_ADDRESS_01 , PGX_AMG88XX_REGISTER_RESET_VALUE_INITIAL ) == PGX_NOK ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_DEVICE1_REGISTER_RESET , PGX_ERROR_ERROR );
				#endif
				return ( PGX_NOK );
			}
		#endif
		#if ( PGIMX_AMG88XX_DEVICE_02_ENABLE == PGX_ENABLE )
			if ( pgx_amg88xx_reset( PGIMX_AMG88XX_ADDRESS_01 , PGX_AMG88XX_REGISTER_RESET_VALUE_INITIAL ) == PGX_NOK ) {
						#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_DEVICE2_REGISTER_RESET , PGX_ERROR_ERROR );
				#endif
				return ( PGX_NOK );
			}
		#endif
		//Set frame-rate to #10[FPS]
		#if ( PGIMX_AMG88XX_DEVICE_01_ENABLE == PGX_ENABLE )
			if ( pgx_amg88xx_framerate( PGIMX_AMG88XX_ADDRESS_01 , PGX_AMG88XX_REGISTER_FRAMERATE_10FPS ) == PGX_NOK ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_DEVICE1_REGISTER_FRAMERATE , PGX_ERROR_ERROR );
				#endif
				return ( PGX_NOK );
			}
		#endif
		#if ( PGIMX_AMG88XX_DEVICE_02_ENABLE == PGX_ENABLE )
			if ( pgx_amg88xx_framerate( PGIMX_AMG88XX_ADDRESS_02 , PGX_AMG88XX_REGISTER_FRAMERATE_10FPS ) == PGX_NOK ) {
						#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_DEVICE2_REGISTER_FRAMERATE , PGX_ERROR_ERROR );
				#endif
				return ( PGX_NOK );
			}
		#endif
		//Disable IRQ
		#if ( PGIMX_AMG88XX_DEVICE_01_ENABLE == PGX_ENABLE )
			if ( pgx_amg88xx_interrupt_enable( PGIMX_AMG88XX_ADDRESS_01 , PGX_AMG88XX_REGISTER_INTERRUPT_DISABLE ) == PGX_NOK ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_DEVICE1_REGISTER_INTERRUPT_DISABLE , PGX_ERROR_ERROR );
				#endif
				return ( PGX_NOK );
			}
		#endif
		#if ( PGIMX_AMG88XX_DEVICE_02_ENABLE == PGX_ENABLE )
			if ( pgx_amg88xx_interrupt_enable( PGIMX_AMG88XX_ADDRESS_02 , PGX_AMG88XX_REGISTER_INTERRUPT_DISABLE ) == PGX_NOK ) {
						#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_DEVICE2_REGISTER_INTERRUPT_DISABLE , PGX_ERROR_ERROR );
				#endif
				return ( PGX_NOK );
			}
		#endif
		//Wait to device become ready 
		pgx_delay_msec( 100 );
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	//---[ End Init ]---
	
	
	//---[ Reset ]---
	_pgx_Uint8	pgx_amg88xx_reset( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue ) {
		//--------------------------------------------------
		if ( pgx_i2c_write_register( DeviceAddress , PGX_AMG88XX_REGISTER_RESET_ADDRESS , RegisterValue , NULL , PGX_NONE ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_GENERAL_REGISTER_RESET , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	//---[ End Reset ]---

	
	//---[ Mode ]---
	_pgx_Uint8	pgx_amg88xx_mode( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue ) {
		//--------------------------------------------------
		if ( pgx_i2c_write_register( DeviceAddress , PGX_AMG88XX_REGISTER_POWER_CONTROL_ADDRESS , RegisterValue , NULL , PGX_NONE ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_GENERAL_REGISTER_MODE , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	//---[ End Mode ]---
	
	
	//---[ FrameRate ]---
	_pgx_Uint8	pgx_amg88xx_framerate( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue ) {
		//--------------------------------------------------
		if ( pgx_i2c_write_register( DeviceAddress , PGX_AMG88XX_REGISTER_FRAMERATE_ADDRESS , RegisterValue , NULL , PGX_NONE ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_GENERAL_REGISTER_FRAMERATE , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	//---[ End FrameRate ]---

	
	//---[ Interrupt ]---
	_pgx_Uint8	pgx_amg88xx_interrupt_mode( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue ) {
		//--------------------------------------------------
		if ( pgx_i2c_write_register( DeviceAddress , PGX_AMG88XX_REGISTER_INTERRUPT_ADDRESS , RegisterValue , NULL , PGX_NONE ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_GENERAL_REGISTER_INTERRUPT_MODE , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	
	_pgx_Uint8	pgx_amg88xx_interrupt_enable( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue ) {
		//--------------------------------------------------
		if ( pgx_i2c_write_register( DeviceAddress , PGX_AMG88XX_REGISTER_INTERRUPT_ADDRESS , RegisterValue , NULL , PGX_NONE ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_GENERAL_REGISTER_INTERRUPT_ENABLE , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	//---[ End Interrupt ]---
	
	
	//---[ Interrupt Hardware Check ]---
	#if ( ( ( PGIMX_AMG88XX_DEVICE_01_ENABLE == PGX_YES ) && ( PGX_AMG88XX_IRQ_DEVICE1 != PGX_MISSING ) ) || ( ( PGIMX_AMG88XX_DEVICE_02_ENABLE == PGX_YES ) && ( PGX_AMG88XX_IRQ_DEVICE2 != PGX_MISSING ) ) )
		_pgx_Uint8	pgx_amg88xx_interrupt_hardware_check( _pgx_Uint8 DeviceAddress ) {
			//--------------------------------------------------
			if ( DeviceAddress == PGIMX_AMG88XX_ADDRESS_01 )
				if ( PGX_AMG88XX_IRQ_DEVICE1 ) {
					return ( PGX_YES );
				}
				return ( PGX_NO );
			}
			else {
			if ( DeviceAddress == PGIMX_AMG88XX_ADDRESS_02 )
				if ( PGX_AMG88XX_IRQ_DEVICE2 ) {
					return ( PGX_YES );
				}
				return ( PGX_NO );
			}
		}
	#endif
	//---[ End Interrupt  Hardware Check ]---
	
	
	//---[ Status Check ]---
	_pgx_Uint8	pgx_amg88xx_status_check( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue ) {
		//--------------------------------------------------
		_pgx_Uint8	status_check;
		
		if ( pgx_i2c_read_register( DeviceAddress , PGX_AMG88XX_REGISTER_STATUS_ADDRESS , &status_check , 1 ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_STATUS_READ , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		else {
			switch ( RegisterValue ) {
				case PGX_AMG88XX_REGISTER_STATUS_GLOBAL : {
					if ( status_check & PGX_AMG88XX_REGISTER_STATUS_GLOBAL )
						return ( PGX_AMG88XX_REGISTER_STATUS_GLOBAL );
				}
				case PGX_AMG88XX_REGISTER_STATUS_THERMISTOR : {
					if ( status_check & PGX_AMG88XX_REGISTER_STATUS_THERMISTOR )
						return ( PGX_AMG88XX_REGISTER_STATUS_THERMISTOR );
				}
				case PGX_AMG88XX_REGISTER_STATUS_TEMPERATURE : {
					if ( status_check & PGX_AMG88XX_REGISTER_STATUS_TEMPERATURE )
						return ( PGX_AMG88XX_REGISTER_STATUS_TEMPERATURE );
				}
				case PGX_AMG88XX_REGISTER_STATUS_INTERRUPT : {
					if ( status_check & PGX_AMG88XX_REGISTER_STATUS_INTERRUPT )
						return ( PGX_AMG88XX_REGISTER_STATUS_INTERRUPT );
				}
				default : {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
					#endif
					return ( PGX_OK );
				}
			}
		}
	}
	//---[ End Status Check ]---
	
	
	//---[ Status Clear ]---
	_pgx_Uint8	pgx_amg88xx_status_clear( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterValue ) {
		//--------------------------------------------------
		_pgx_Uint8	status_clear;
		
		if ( pgx_i2c_read_register( DeviceAddress , PGX_AMG88XX_REGISTER_STATUS_ADDRESS , &status_clear , 1 ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_STATUS_READ , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		else {
			switch ( RegisterValue ) {
				case PGX_AMG88XX_REGISTER_STATUS_GLOBAL : {
					status_clear = PGX_AMG88XX_REGISTER_STATUS_GLOBAL;
				}
				case PGX_AMG88XX_REGISTER_STATUS_THERMISTOR : {
					status_clear = PGX_AMG88XX_REGISTER_STATUS_THERMISTOR;
				}
				case PGX_AMG88XX_REGISTER_STATUS_TEMPERATURE : {
					status_clear = PGX_AMG88XX_REGISTER_STATUS_TEMPERATURE;
				}
				case PGX_AMG88XX_REGISTER_STATUS_INTERRUPT : {
					status_clear = PGX_AMG88XX_REGISTER_STATUS_INTERRUPT;
				}
				default : {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_I2C , PGX_AMG88XX_ERROR_STATUS_WRONG_FLAG , PGX_ERROR_OK );
					#endif
					return ( PGX_NOK );
				}
			}
		}
		if ( pgx_i2c_write_register( DeviceAddress , PGX_AMG88XX_REGISTER_STATUS_ADDRESS , status_clear , NULL , PGX_NONE ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_STATUS_WRITE , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	//---[ End Status Clear ]---
	
	
	//---[ Average ]---
	_pgx_Uint8	pgx_amg88xx_average( _pgx_Uint8 DeviceAddress , _pgx_Uint8 Flag ) {
		//--------------------------------------------------
		_pgx_Uint8	t_value;
		
		if ( Flag == PGX_ON ) {
			t_value = PGX_AMG88XX_REGISTER_AVERAGE_ENABLE;
		}
		else {
			t_value = PGX_AMG88XX_REGISTER_AVERAGE_DISABLE;
		}
		if ( pgx_i2c_write_register( DeviceAddress , PGX_AMG88XX_REGISTER_AVERAGE_ADDRESS , t_value , NULL , PGX_NONE ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_AVERAGE_SET , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	//---[ End Average ]---
	
	
	//---[ Interrupt Level ]---
	_pgx_Uint8	pgx_amg88xx_interrupt_level( _pgx_Uint8 DeviceAddress , _pgx_Uint8 RegisterSelect , _pgx_Uint16 RegisterValue ) {
		//--------------------------------------------------
		//	RegisterValue = 12[bit] Upper:[----0000] Lower[0000.0000]
		//--------------------------------------------------
		_pgx_Uint8	t_register_low;
		_pgx_Uint8	t_register_high;
		_pgx_Uint8	t_value_low;
		_pgx_Uint8	t_value_high;
		
		switch ( RegisterSelect ) {
			case PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_SELECT_LIMIT_LOWER : {
				t_register_low = PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_LOWER_L;
				t_register_high = PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_LOWER_H;
			}
			case PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_SELECT_LIMIT_UPPER : {
				t_register_low = PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_UPPER_L;
				t_register_high = PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_UPPER_H;
			}
			case PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_SELECT_LIMIT_HYSTERESIS : {
				t_register_low = PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_HYSTERESIS_L;
				t_register_high = PGX_AMG88XX_REGISTER_INTERRUPT_LEVEL_ADDRESS_HYSTERESIS_H;
			}
			default : {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_I2C , PGX_AMG88XX_ERROR_INTERRUPT_LEVEL_REGISTER_WRONG , PGX_ERROR_OK );
				#endif
				return ( PGX_NOK );
			}
		}	
		t_value_low = (_pgx_Uint8)( RegisterValue & 0x00FF );
		t_value_high = ( (_pgx_Uint8)( RegisterValue & 0x0F00 ) >> 8 );
		if ( pgx_i2c_write_register( DeviceAddress , t_register_low , t_value_low , NULL , PGX_NONE ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_INTERRUPT_LEVEL_SET_LOW , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		if ( pgx_i2c_write_register( DeviceAddress , t_register_high , t_value_high , NULL , PGX_NONE ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_INTERRUPT_LEVEL_SET_HIGH , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	//---[ End yInterrupt Level ]---
	
	
	//---[ Interrupt Table ]---
	_pgx_Uint8	pgx_amg88xx_interrupt_pixel_set( _pgx_Uint8 DeviceAddress , _pgx_Uint8 Position_X , _pgx_Uint8 Position_Y ) {
		//--------------------------------------------------
		_pgx_Uint8	t_register;
		_pgx_Uint8	t_value;
		
		t_value = 0x01;
		t_value = t_register << Position_X;
		t_register = PGX_AMG88XX_REGISTER_INTERRUPT_TABLE_ADDRESS_INT0 + Position_Y;
		
		if ( pgx_i2c_write_register( DeviceAddress , t_register , t_value , NULL , PGX_NONE ) == PGX_NOK ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_INTERRUPT_PIXEL_SET_FAILED , PGX_ERROR_ERROR );
			#endif
			return ( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	//---[ End Interrupt Table ]---
	
	
	//---[ Pixel Map ]---
	_pgx_Uint8	pgx_amg88xx_pixel_map_read( _pgx_Uint8 DeviceAddress , _pgx_Uint16 * PixelMap ) {
		//--------------------------------------------------
		_pgx_Uint8	idx;
		_pgx_Uint8	value_8;
		_pgx_Uint16	value_16;
		
		for ( idx = 0; idx < PGX_AMG88XX_MAP_SIZE; ) {	//First byte read: pixel #0, byte L
			if ( pgx_i2c_read_register( DeviceAddress , ( PGX_AMG88XX_REGISTER_MAP_ADDRESS_T01L + idx ) , &value_8 , PGX_AMG88XX_MAP_SIZE ) == PGX_NOK ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_MAP_READ_LOW_BYTE_FAILED , PGX_ERROR_ERROR );
				#endif
				return ( PGX_NOK );
			}
			idx++;
			value_16 = (_pgx_Uint16)value_8;
			if ( pgx_i2c_read_register( DeviceAddress , ( PGX_AMG88XX_REGISTER_MAP_ADDRESS_T01L + idx ) , &value_8 , PGX_AMG88XX_MAP_SIZE ) == PGX_NOK ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_AMG88XX , PGX_AMG88XX_ERROR_MAP_READ_HIGH_BYTE_FAILED , PGX_ERROR_ERROR );
				#endif
				return ( PGX_NOK );
			}
			*( PixelMap + ( idx / 2 ) ) = value_16 + ( ( (_pgx_Uint16)value_8 ) << 8 );
			idx++;
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_I2C , PGX_OK , PGX_ERROR_OK );
		#endif
		return ( PGX_OK );
	}
	//---[ End Pixel Map ]---
#endif


