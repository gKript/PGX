/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_sensor_setup_public.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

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
		\file		pgx_sensor_setup_public.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		SENSOR module configuration public file.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This file is defined as public and therefore must be edited for proper configuration of the library.
*/

#ifndef _PGIMX_SENSOR_SETUP_PUBLIC_H_
	#define _PGIMX_SENSOR_SETUP_PUBLIC_H_

	#if ( PGIMX_SENSOR == PGX_ENABLE )
	
		//		S E N S O R S   E N A B L I N G
		#define PGIMX_SENSOR_ADC_REF							PGX_DISABLE				//!< Must be: PGX_ENABLE || PGX_DISABLE
		#define PGIMX_SENSOR_NTC								PGX_DISABLE				//!< Must be: PGX_ENABLE || PGX_DISABLE

		//------------------------------------------------------------------------------
		//		S E N S O R   C O N F I G   |   A D C _ R E F
		//------------------------------------------------------------------------------		
		#if ( PGIMX_SENSOR_ADC_REF == PGX_ENABLE )
			#define	PGIMX_SENSOR_ADC_REF_CH					PGX_CH_1					//!< Must be: PGX_CH_0, PGX_CH_1, PGX_CH_2, and so on... (See ADC-Module documentation )
			#define	PGIMX_SENSOR_ADC_REF_MV					2490					//!< The ouput voltage of ADC-Ref sensor in [mV] (2.49 V = 2490). The code uses PGIMX_SENSOR_ADC_REF_VOLT [V], computed from this value.
		#endif

		//------------------------------------------------------------------------------
		//		S E N S O R   C O N F I G   |   N T C
		//------------------------------------------------------------------------------		
		#if ( PGIMX_SENSOR_NTC == PGX_ENABLE )
		
			//		N T C  -  P A R A M E T E R S									(Common value for all ntc)
			#define	PGIMX_SENSOR_NTC_RES_REF					10000.0					//!< The reference resistance for the reference temperature [Ohm]
			#define	PGIMX_SENSOR_NTC_TEMP_REF				25.0					//!< The reference temperature in Celsius degrees for the reference resistance
			#define	PGIMX_SENSOR_NTC_BETA 					3988					//!< Ntc BETA constant
			#define PGIMX_SENSOR_NTC_COEF_A					1.028444E-3				//!< Ntc "A" coefficient
			#define PGIMX_SENSOR_NTC_COEF_B					2.392435E-4				//!< Ntc "B" coefficient
			#define PGIMX_SENSOR_NTC_COEF_C					1.562216E-7				//!< Ntc "C" coefficient

			//		C A L C U L A T I O N  -  M E T H O D							(Common for all ntc)
			#define	PGIMX_SENSOR_NTC_CALCULATION_METHOD		PGX_SENSOR_METHOD_COEF	//!< Must be: PGX_SENSOR_METHOD_BETA || PGX_SENSOR_METHOD_COEF

			//		C I R C U I T  -  C O M P O N E N T S							(Common value for all ntc)
			#define PGIMX_SENSOR_NTC_HIGH_RESISTOR			10002.0					//!< High side resitor exact value [Ohm]
			
			//		A C Q U I S I T I O N  -  P A R A M E T E R S					(Common value for all ntc)
			#define	PGIMX_SENSOR_NTC_USE_ADCREF				PGX_NO					//!< Must be: PGX_YES || PGX_NO
			#define	PGIMX_SENSOR_NTC_AD_AVERAGE				10						//!< Number of averages for measurement
			#define	PGIMX_SENSOR_NTC_AD_ROW_GUARD_MIN		5						//!< Guard limit on the minimum acquired row value (shorted sensor detection)
			#define	PGIMX_SENSOR_NTC_AD_ROW_GUARD_MAX		50						//!< Guard limit on the maximum acquired row value (unplugged sensor detection)
			
			//		U S E R   D E F I N E D   N T C   S E N S O R   P I N
			//		(Please replace "sensorname" with the name of the sensor so that it can be more easy to use with a mnemonic name.)
			#define	PGIMX_SENSOR_NTC_USER_0_sensorname		PGX_CH_0					//!< Must be: PGX_CH_0, PGX_CH_1, PGX_CH_2, and so on... (See ADC-Module documentation )
			#define	PGIMX_SENSOR_NTC_USER_1_sensorname		PGX_CH_1					//!< Must be: PGX_CH_0, PGX_CH_1, PGX_CH_2, and so on... (See ADC-Module documentation )
			#define	PGIMX_SENSOR_NTC_USER_2_sensorname		PGX_CH_2					//!< Must be: PGX_CH_0, PGX_CH_1, PGX_CH_2, and so on... (See ADC-Module documentation )
			#define	PGIMX_SENSOR_NTC_USER_3_sensorname		PGX_CH_3					//!< Must be: PGX_CH_0, PGX_CH_1, PGX_CH_2, and so on... (See ADC-Module documentation )
			#define	PGIMX_SENSOR_NTC_USER_4_sensorname		PGX_CH_4					//!< Must be: PGX_CH_0, PGX_CH_1, PGX_CH_2, and so on... (See ADC-Module documentation )
			#define	PGIMX_SENSOR_NTC_USER_5_sensorname		PGX_CH_5					//!< Must be: PGX_CH_0, PGX_CH_1, PGX_CH_2, and so on... (See ADC-Module documentation )
			#define	PGIMX_SENSOR_NTC_USER_6_sensorname		PGX_CH_6					//!< Must be: PGX_CH_0, PGX_CH_1, PGX_CH_2, and so on... (See ADC-Module documentation )
			#define	PGIMX_SENSOR_NTC_USER_7_sensorname		PGX_CH_7					//!< Must be: PGX_CH_0, PGX_CH_1, PGX_CH_2, and so on... (See ADC-Module documentation )
			
		#endif
	#endif
#endif /* _PGIMX_SENSOR_SETUP_PUBLIC_H_ */



