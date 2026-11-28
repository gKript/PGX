/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_sensor.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_sensor.h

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
		\file		pgx_sensor.c
		\version	0.5-0
		\date		2002 - 2015
		\brief		It configures and manages the SENSOR module
		\author		Danilo Zannoni (AsYntote)
		\author		Corrado Tumiati (SkyMatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/



#include "pgx.h"

#if ( PGIMX_SENSOR == PGX_ENABLE )

	//Working only in Celsius degees. If required Fahrenheit, must convert by pgx_conversion module in next release.
	//AD_CONVERTER module must be already configured.
	
	#if	( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif

	#if ( PGIMX_SENSOR_ADC_REF == PGX_ENABLE )
		_pgx_float	pgx_sensor_adc_ref_volt_measured;
	#endif
	
	#if ( PGIMX_SENSOR_NTC == PGX_ENABLE )
		_pgx_float	pgx_sensor_ntc_tempc_measured;
	#endif

	//---[ Sensor Adc Ref ]---
	#if ( PGIMX_SENSOR_ADC_REF == PGX_ENABLE )
		_pgx_float	pgx_sensor_adc_ref( void ) {
			//--------------------------------------------------------------------
			//Connect the analog input selected in pgx_sensor_setup_public.h to a stable voltage reference "volt_ref".
			//Such as for example 2.5V by a TL431 powered between VDD and GND.
			//volt_ad_ref = ( ( PGIMX_SENSOR_ADC_REF_VOLT * PGX_ADC_RES_STEPS ) / pgx_adc_get( ) );
			//i.e.: 5 = ( ( 2.5 * 1024 ) / 512 )	
			//If volt_ad_ref used by AD MODULE is Vdd, it returns the power supply voltage value.
			pgx_adc_start( PGIMX_SENSOR_ADC_REF_CH );

			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_SENSOR , PGX_SENSOR_ADC_REF_ERROR_OK , PGX_ERROR_OK );
			#endif

			pgx_sensor_adc_ref_volt_measured = ( ( PGIMX_SENSOR_ADC_REF_VOLT * PGX_ADC_RES_STEPS ) / pgx_adc_get( ) );
			return( pgx_sensor_adc_ref_volt_measured );	
		}
	#endif
	//---[ END Sensor Adc Ref ]---

	//---[ Sensor Ntc ]---
	#if ( PGIMX_SENSOR_NTC == PGX_ENABLE )
		_pgx_float	pgx_sensor_ntc( _pgx_Uint8 ad_channel ) {
			//--------------------------------------------------------------------
			_pgx_float	Ntc_Res, Ntc_Volt, Supply_Volt;
			_pgx_Uint32	Ad_Measure_Accumulator = 0;
			_pgx_Uint8	Ad_Measure_Avg_Index;
			
			//Power supply voltage selection
			#if ( ( PGIMX_SENSOR_ADC_REF == ENABLE ) && ( PGIMX_SENSOR_NTC_USE_ADCREF == PGX_YES ) )
				Supply_Volt = pgx_sensor_adc_ref();
			#else
				Supply_Volt = PGX_USER_SUPPLY_VOLT;
			#endif
				
			Ad_Measure_Accumulator = pgx_adc_start_avg( ad_channel , PGIMX_SENSOR_NTC_AD_AVERAGE );
			
			#if PGX_ERROR_IS_ENABLE
				if( pgx_adc_get( ) >= ( PGX_ADC_RES_STEPS - PGIMX_SENSOR_NTC_AD_ROW_GUARD_MAX ) ) {
						pgx_error_set( PGX_ERROR_SENSOR , PGX_SENSOR_NTC_ERROR_UNPLUGGED , PGX_ERROR_CRITICAL );
						//Show error "Sensor on the #ad_channel disconnected!" (Identify the sensor)
				}
				if( ( pgx_adc_get( ) <= PGIMX_SENSOR_NTC_AD_ROW_GUARD_MIN) ) {
						pgx_error_set( PGX_ERROR_SENSOR , PGX_SENSOR_NTC_ERROR_SHORTED , PGX_ERROR_CRITICAL );
						//Show error "Sensor on the #ad_channel in short-circuit!" (Identify the sensor)
				}
			#endif

			//Calculation of ntc voltage
			Ntc_Volt = ( Supply_Volt * Ad_Measure_Accumulator / PGX_ADC_RES_STEPS );
			
			//Calculation of ntc resistance value
			Ntc_Res = ( ( Ntc_Volt * PGIMX_SENSOR_NTC_HIGH_RESISTOR ) / ( Supply_Volt - Ntc_Volt ) );
			
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_SENSOR , PGX_SENSOR_NTC_ERROR_OK , PGX_ERROR_OK );
			#endif
			
			#if ( PGIMX_SENSOR_NTC_CALCULATION_METHOD == PGX_SENSOR_METHOD_BETA )
				//Using BETA
				// 1/T = (1/T0) + (1/B)*ln(R/R0)  =>  T = 1 / ( (1/T0) + ( (1/B)*ln(R/R0) ) )	//ln = logaritmo NATURALE (log() in C)!
				//return( (_pgx_int16)( ( 1.0 / ( ( 1.0 / NTC_T_ZERO ) + ( ( 1.0 / Ntc_Beta ) * log( Ntc_Res / NTC_R_ZERO ) ) ) ) - NTC_KELVIN_CONST ) ); 
				// Result of the calculation in Celsius degrees
				pgx_sensor_ntc_tempc_measured = ( ( 1.0 / ( ( 1.0 / ( PGIMX_SENSOR_NTC_TEMP_REF + PGX_CONSTANTS_KELVIN_CONST ) ) + ( ( 1.0 / PGIMX_SENSOR_NTC_BETA ) * log ( Ntc_Res / PGIMX_SENSOR_NTC_RES_REF ) ) ) ) - PGX_CONSTANTS_KELVIN_CONST );
			#endif
			#if ( PGIMX_SENSOR_NTC_CALCULATION_METHOD == PGX_SENSOR_METHOD_COEF )
				//Using "A", "B", "C" coefficients
				//(_pgx_int16)( ( 1.0 / ( a + ( b * ( log R ) ) + ( c * log ( R ) * log ( R ) * log ( R ) ) ) ) - 273.15 )
				// Result of the calculation in Celsius degrees 
				pgx_sensor_ntc_tempc_measured = ( ( 1.0 / ( PGIMX_SENSOR_NTC_COEF_A + ( PGIMX_SENSOR_NTC_COEF_B * ( log ( Ntc_Res ) ) ) + ( PGIMX_SENSOR_NTC_COEF_C * log ( Ntc_Res ) * log ( Ntc_Res ) * log ( Ntc_Res ) ) ) ) + PGX_CONSTANTS_KELVIN_CONST );
			#endif
			return( pgx_sensor_ntc_tempc_measured );	// Returns in Celsius degrees 
		}
	#endif
	//---[ END Sensor Ntc ]---		
#endif


