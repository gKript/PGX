/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_adc.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_adc.h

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
		\file		pgx_adc.c
		\version	0.5-0
		\date		2002 - 2015
		\brief		It configures and manages the ADC module, calculating and setting the necessary parameters.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#include "pgx.h"

#if ( PGIMX_AD_CONVERTER == PGX_ENABLE )

	#if	( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif

//	_pgx_int16	pgx_adc_user_scale_min;
//	_pgx_int16	pgx_adc_user_scale_max;

	void pgx_adc_init( void ) {
		pgx_adc_set( PGX_FOSC_PARAM , PGX_FOSC_16 );
		pgx_adc_set( PGX_TAD_PARAM , PGX_TAD_16 );
		pgx_adc_set( PGX_JUSTIFICATION_PARAM , PGX_JUSTIFIED_RIGHT );
//		pgx_adc_user_scale_min = 0;
//		pgx_adc_user_scale_max = pow( 2 , PGX_ADC_RES_BITS ) - 1 ;
	}

	
	void pgx_adc_set( _pgx_Uint8 parameter , _pgx_Uint8 value ) {
		switch( parameter ) {
			case PGX_ANALOG_CHANNELS_PARAM:
			{
				ADCON1 |= PGX_ANALOG_CHANNELS_MASK;
				ADCON1 &= ( PGX_ANALOG_CHANNELS_MASK & (_pgx_Uint8)( 16 - ( value ) ) );
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_ADC , PGX_OK , PGX_ERROR_OK );
				#endif
				break;
			}
			case PGX_FOSC_PARAM:
			{
				ADCON2 |= PGX_FOSC_MASK;
				ADCON2 &= value;
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_ADC , PGX_OK , PGX_ERROR_OK );
				#endif
				break;
			}
			case PGX_TAD_PARAM:
			{
				ADCON2 |= PGX_TAD_MASK;
				ADCON2 &= value;
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_ADC , PGX_OK , PGX_ERROR_OK );
				#endif
				break;
			}
			case PGX_JUSTIFICATION_PARAM:
			{
				ADCON2bits.ADFM = value ;
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_ADC , PGX_OK , PGX_ERROR_OK );
				#endif
				break;
			}
			case PGX_ADC_MODULE:
			{
				ADCON0bits.ADON = value ;
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_ADC , PGX_OK , PGX_ERROR_OK );
				#endif
				break;
			}
//			case PGX_USER_SCALE_MIN:
//			{
//				pgx_adc_user_scale_min = value ;
//				#if PGX_ERROR_IS_ENABLE
//					pgx_error_set( PGX_ERROR_ADC , PGX_OK , PGX_ERROR_OK );
//				#endif
//				break;
//			}
//			case PGX_USER_SCALE_MAX:
//			{
//				pgx_adc_user_scale_max = value ;
//				#if PGX_ERROR_IS_ENABLE
//					pgx_error_set( PGX_ERROR_ADC , PGX_OK , PGX_ERROR_OK );
//				#endif
//				break;
//			}
			default : {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_ADC , PGX_ADC_ERROR , PGX_ERROR_WARNING );
				#endif
			}
		}
	}


	_pgx_Uint16 pgx_adc_start( _pgx_Uint8 channel ) {
		ADCON0 |= PGX_CH_MASK;
		ADCON0 &= channel;
		ADCON0bits.GO = 1;
		if ( PIE1bits.ADIE == PGX_DISABLE ) {
			while( ADCON0bits.GO );
		}
		return pgx_adc_get();
	}

	#if ( PGX_ADC_START_AVG == PGX_INCLUDE )
		_pgx_Uint16 pgx_adc_start_avg( _pgx_Uint8 channel , _pgx_Uint8 average ) {		// if ( PIE1bits.ADIE == PGX_DISABLE ) ???
			_pgx_Uint8 cont;
			_pgx_Uint32 accumulator = 0;
			_pgx_Uint16 res;
			if ( PIE1bits.ADIE == PGX_DISABLE ) {
				if ( average >= PGX_MAX_AVERAGE ) {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_ADC , PGX_ADC_ERROR_NO_AVERAGE , PGX_ERROR_CRITICAL );
					#endif
				}
				else {
					for( cont = 0 ; cont < average ; cont++ ) {
						accumulator += pgx_adc_start( channel );
					}
					res = ( accumulator / average );
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_ADC , PGX_OK , PGX_ERROR_OK );
					#endif
				}
				return res;
			}
			else {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_ADC , PGX_ADC_ERROR_NO_AVERAGE , PGX_ERROR_CRITICAL );
				#endif
				return pgx_adc_start( channel );
			}
		}
	#endif
	
	_pgx_Uint16	pgx_adc_get( void ) {
		_pgx_Uint16_VAL	value_get;
		value_get.byte.HB = ADRESH;
		value_get.byte.LB = ADRESL;
		return value_get.Val;
	}

	#if ( PGX_ADC_GET_USER_SCALE == PGX_INCLUDE )
		_pgx_int16	pgx_adc_get_user_scale( _pgx_int16 Min , _pgx_int16 Max ) {
			return (_pgx_int16)( ( ( (float)( Max - Min ) / ( PGX_ADC_RES_STEPS - 1 ) ) * pgx_adc_get() ) + Min );
		}
	#endif
	
	#if ( PGX_ADC_GET_PERC == PGX_INCLUDE )
		_pgx_Uint8	pgx_adc_get_perc( void ) {
			return (_pgx_Uint8)( ( 100.0 / ( PGX_ADC_RES_STEPS - 1 ) * pgx_adc_get() ) );
		}
	#endif
	
	#if ( PGX_ADC_GET_PERC_F == PGX_INCLUDE )
		float	pgx_adc_get_perc_f( void ) {
			return (float)( ( 100.0 / ( PGX_ADC_RES_STEPS - 1 ) ) * pgx_adc_get() );
		}
	#endif
	
#endif

		
