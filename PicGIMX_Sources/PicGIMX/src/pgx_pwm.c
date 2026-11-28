/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_pwm.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_pwm.h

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
		\file		pgx_pwm.c
		\version	0.5-0
		\date		2002 - 2015
		\brief		It configures and manages the PWM module, calculating and setting the necessary parameters
		\author		Danilo Zannoni (AsYntote)
		\author		Corrado Tumiati (SkyMatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/


#include "pgx.h"

#if ( PGIMX_PWM == PGX_ENABLE )

	#if	( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif
	
	/*
	28-pin devices have 2 STANDARD CCP	modules,
	40/44-pin devices have one STANDARD CCP module and one ENHANCED-CCP module.
	*/
	
	//_pgx_float	pgx_pwm_tosc;									// Time in [us] = 1 / (fclock [MHz])
	
	_pgx_float	pgx_pwm_freq;									// [Hz]
	_pgx_float	pgx_pwm_freq_min;								// [Hz]
	_pgx_float	pgx_pwm_freq_max;								// [Hz]

	_pgx_float	pgx_pwm_period;									// [s]
	_pgx_float	pgx_pwm_period_min;								// [s]
	_pgx_float	pgx_pwm_period_max;								// [s]
	_pgx_float	pgx_pwm_period_max_no_prescaler;					// [s]
	_pgx_Uint8	pgx_pwm_pr2_reg_value;							// 8bit
	_pgx_Uint8	pgx_pwm_tmr2_prescaler;							// 1,4,16
	
	#if ( PGX_PWM_DC_RES_MAX == PGX_INCLUDE )
		_pgx_float	pgx_pwm_dutycycle_resolution_max;			// [bit]; Max 10 bit
	#endif
	
	_pgx_Uint8_BITS	pgx_pwm_state;								// PWM running flag; If PWM1 is running: Bit1=1; If PWM2 is stopped: Bit2=0;
	
	#if ( PGIMX_PWM_1 == PGX_ENABLE )
		_pgx_float	pgx_pwm_1_dutycycle_100;						// Percent value of pwm 1;
		_pgx_float	pgx_pwm_1_dutycycle;							// [s]
		_pgx_Uint16	pgx_pwm_1_dutycycle_reg;						// CCPRXL:CCPXCON<5:4> 10bit
	#endif

	#if ( PGIMX_PWM_2 == PGX_ENABLE )
		_pgx_float	pgx_pwm_2_dutycycle_100;						// Percent value of pwm 2;
		_pgx_float	pgx_pwm_2_dutycycle; 						// [s]
		_pgx_Uint16	pgx_pwm_2_dutycycle_reg;						// CCPRXL:CCPXCON<5:4> 10bit
	#endif

	#if ( ( PGIMX_PWM_1 == PGX_ENABLE ) && ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) ) || \
		( ( PGIMX_PWM_2 == PGX_ENABLE ) && ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) )
//	#if ( ( ( PGIMX_PWM_1 == PGX_ENABLE ) && ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) ) || ( ( PGIMX_PWM_2 == PGX_ENABLE ) && ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) ) )		//kmod
		_pgx_Uint8	pgx_pwm_deadtime_cyclemachine;				// # cycle-machine to be assigned to dead-time
		_pgx_Uint8	pgx_pwm_deadtime_us_max;						// Maximum time in micro-sedonds [us] available for the dead time 
	#endif
		
		
	//---[ Pwm Init ]---
	_pgx_int8	pgx_pwm_init( void ) {
	
		T2CONbits.TMR2ON = 0;									// Stop common timer
		PGX_PWM_FLAGS = 0x00;									// Clear all flag bit
		
		//--------------------------------------------------
		//	Calculation: PWM Period = [(PR2) + 1] * 4 * TOSC * (TMR2 Prescale Value)
		//	Calculation: PWM Duty Cycle = (CCPRXL:CCPXCON<5:4>) * TOSC * (TMR2 Prescale Value)
		pgx_pwm_period_min = ( ( ( PGX_PWM_PR2_REG_MIN + 1 ) * PGX_PWM_FOSC_DIVIDER * PGX_PWM_TMR2_PRESCALER_MIN ) / ( PGX_CLOCK * 1000000 ) );	//[s]
		pgx_pwm_period_max = ( ( ( PGX_PWM_PR2_REG_MAX + 1 ) * PGX_PWM_FOSC_DIVIDER * PGX_PWM_TMR2_PRESCALER_MAX ) / ( PGX_CLOCK * 1000000 ) );	//[s]
		pgx_pwm_freq_min = ( 1 / pgx_pwm_period_max );
		pgx_pwm_freq_max = ( 1 / pgx_pwm_period_min );
		pgx_pwm_period_max_no_prescaler = ( ( ( PGX_PWM_PR2_REG_MAX + 1 ) * PGX_PWM_FOSC_DIVIDER * PGX_PWM_TMR2_PRESCALER_MIN ) / ( PGX_CLOCK * 1000000 ) );	//sec

		//--------------------------------------------------
		//	Calculation: Tosc = ( 1 / PGX_CLOCK )[us]
		//	pgx_pwm_tosc = ( 1 / PGX_CLOCK );												// PGX_CLOCK is in [MHz], than T is in [us]
			
		//--------------------------------------------------
		//	ENHANCED-MODE:
//		#if ( ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF != SINGLE_OUT ) ) || \
//			( ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF != SINGLE_OUT ) )		
//			#if ( ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF == HALF_OUT ) ) || \
//				( ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_2_OUT_CONF == HALF_OUT ) )
				
		#if ( ( ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF != SINGLE_OUT ) ) || ( ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF != SINGLE_OUT ) ) )
			#if ( ( ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF == HALF_OUT ) ) || ( ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_2_OUT_CONF == HALF_OUT ) ) )
				//--------------------------------------------------
				//	DEAD-TIME:			( Only available in Enhanced mode && Half-Bridge )
				pgx_pwm_deadtime_cyclemachine = (_pgx_Uint8)( PGX_PWM_DEAD_TIME / ( ( 1 / PGX_CLOCK ) * PGX_TCYCLEPERI ) );
				pgx_pwm_deadtime_us_max = ( ( 1 / PGX_CLOCK ) * PGX_TCYCLEPERI * 0x7F );	// [us] (Resolution is one cycle-machine: ( ( 1 / PGX_CLOCK ) * PGX_TCYCLEPERI ) ); Non necessaria alle funzioni
				
				if ( pgx_pwm_deadtime_cyclemachine > 0x7F ) {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_DEAD_TIME_OVER , PGX_ERROR_ERROR );
					#endif
					return PGX_NOK;
				}
				else {
					PWM1CON = PWM1CON + pgx_pwm_deadtime_cyclemachine;	//pgx_pwm_deadtime_cyclemachine & 0x7F
				}
			#endif
			
			//--------------------------------------------------
			//	AUTO-SHUTDOWN		( Only available in the Enhanced mode )
			#if ( PGX_PWM_AUTO_SHUTDOWN == PGX_DISABLE )
				ECCP1ASbits.ECCPASE = 0;								// Clear fault flag; 1 = shutdown state; 0 = pwm is operating
				
				ECCP1ASbits.ECCPAS2 = 0;								// Auto-Shtdown DISABLED. No fault source
				ECCP1ASbits.ECCPAS1 = 0;
				ECCP1ASbits.ECCPAS0 = 0;
			#endif
			
			#if ( PGX_PWM_AUTO_SHUTDOWN == PGX_ENABLE )
				ECCP1ASbits.ECCPASE = 0;								// Clear fault flag; 1 = shutdown state; 0 = pwm is operating
				
				//	MODE
				#if ( PGX_PWM_AUTO_SHUTDOWN_MODE == PGX_AUTOMATIC )		
					PWM1CONbits.PRSEN = 1;								// ECCP1ASbits.ECCPASE will be resetted automatically and PWM will restart on event goes away
				#endif
				#if ( PGX_PWM_AUTO_SHUTDOWN_MODE == PGX_MANUAL )
					PWM1CONbits.PRSEN = 0;								// ECCP1ASbits.ECCPASE must be resetted manually by pgx_pwm_restart() to restart PWM, but after event is gone away
				#endif
				
				//	OUTPUT STATE ON FAIL
				//	AC
				#if ( PGX_PWM_AUTO_SHUTDOWN_STATE_AC == PGX_LOW )
					ECCP1ASbits.PSSAC1 = 0;
					ECCP1ASbits.PSSAC0 = 0;
				#endif
				#if ( PGX_PWM_AUTO_SHUTDOWN_STATE_AC == PGX_HIGH )
					ECCP1ASbits.PSSAC1 = 0;
					ECCP1ASbits.PSSAC0 = 1;
				#endif
				#if ( PGX_PWM_AUTO_SHUTDOWN_STATE_AC == PGX_TRISTATE )
					ECCP1ASbits.PSSAC1 = 1;
					ECCP1ASbits.PSSAC0 = 0;
				#endif
				
				//	BD
				#if ( PGX_PWM_AUTO_SHUTDOWN_STATE_BD == PGX_LOW )
					ECCP1ASbits.PSSBD1 = 0;
					ECCP1ASbits.PSSBD0 = 0;
				#endif
				#if ( PGX_PWM_AUTO_SHUTDOWN_STATE_BD == PGX_HIGH )
					ECCP1ASbits.PSSBD1 = 0;
					ECCP1ASbits.PSSBD0 = 1;
				#endif
				#if ( PGX_PWM_AUTO_SHUTDOWN_STATE_BD == PGX_TRISTATE )
					ECCP1ASbits.PSSBD1 = 1;
					ECCP1ASbits.PSSBD0 = 0;
				#endif
				
				//	Enabling...
				ECCP1ASbits.ECCPAS2 = 1;								// Auto-Shutdown ENABLED. Only FLT0 pin is e fault source
				ECCP1ASbits.ECCPAS1 = 0;
				ECCP1ASbits.ECCPAS0 = 0;
			#endif
		#endif
		
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_PWM , PGX_DONE , PGX_ERROR_OK );
		#endif
		return PGX_OK;
		
		//TRIS reg will be set by C18 cal functions
	}
	//---[ END Pwm Init ]---	


	//---[ Pwm Set Frequency or Period ]---								// Pwm frequency is common for all channel
	_pgx_int8	pgx_pwm_set( _pgx_float pwm_value , _pgx_Uint8 unit_measure ) {
		
		T2CONbits.TMR2ON = 0;											// Stop PWM signal.
			
		//--------------------------------------------------
		//If pwm_value is a FREQUENCY:
		if ( ( unit_measure == PGX_MHZ ) || ( unit_measure == PGX_KHZ ) || ( unit_measure == PGX_HZ ) ) {
			
			if ( unit_measure == PGX_MHZ )
				pwm_value *= 1000;
			if ( ( unit_measure == PGX_MHZ ) || ( unit_measure == PGX_KHZ ) )
				pwm_value *= 1000;									// Now we have freq in [Hz]!

			// Lower frequency limit check
			if ( pwm_value <= pgx_pwm_freq_min ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_FREQ_TOO_LOW , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
			// Upper frequency limit check
			if ( pwm_value > pgx_pwm_freq_max ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_FREQ_TOO_HIGH , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
			pgx_pwm_freq = pwm_value;								// [Hz]
			pgx_pwm_period = ( 1 / pgx_pwm_freq );					//[s]	<<<===	TARGET!!!
		}
		
		//--------------------------------------------------
		//If pwm_value is a TIME:
		if ( ( unit_measure == PGX_USEC ) || ( unit_measure == PGX_MSEC ) || ( unit_measure == PGX_SEC ) ) {
		
			if ( unit_measure == PGX_USEC )
				pwm_value /= 1000;
			if ( ( unit_measure == PGX_USEC ) || ( unit_measure == PGX_MSEC ) )
				pwm_value /= 1000;										//Now we have time in [s]!

			// Lower period limit check
			if ( pwm_value <= pgx_pwm_period_min ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_PERIOD_TOO_SHORT , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
			// Upper period limit check
			if ( pwm_value > pgx_pwm_period_max ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_PERIOD_TOO_LONG , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
			pgx_pwm_period = pwm_value;									//[s]	<<<===	TARGET!!!
		}
		
		//--------------------------------------------------
		//	PRESCALER:
		//	Searching for the right value
		if ( pgx_pwm_period <= pgx_pwm_period_max_no_prescaler ) {
			pgx_pwm_tmr2_prescaler = 1;
			T2CONbits.T2CKPS1 = 0;										//Set prescaler to 1
			T2CONbits.T2CKPS0 = 0;										//Timer2 Clock Prescale Select bits: "00" = Prescaler is 1
		} 	
		else if ( pgx_pwm_period < ( pgx_pwm_period_max_no_prescaler * 4 ) ) {
			pgx_pwm_tmr2_prescaler = 4;
			T2CONbits.T2CKPS1 = 0;										//Set prescaler to 4
			T2CONbits.T2CKPS0 = 1;										//Timer2 Clock Prescale Select bits: "01" = Prescaler is 4
		} 	
		else {
			pgx_pwm_tmr2_prescaler = 16;
			T2CONbits.T2CKPS1 = 1;										//Set prescaler to 16
			T2CONbits.T2CKPS0 = 0;										//Timer2 Clock Prescale Select bits: "1x" = Prescaler is 16
		}
		
		//--------------------------------------------------
		//	FREQENCY ( PERIOD ):
		//	Computation for the right PR2 register value (It will set frequency)
		//	Calculation: PWM Period = [(PR2) + 1] * 4 * TOSC * (TMR2 Prescale Value)
		pgx_pwm_pr2_reg_value = (_pgx_Uint8)( ( pgx_pwm_period / ( PGX_PWM_FOSC_DIVIDER * ( 1 / ( PGX_CLOCK * 1000000 ) ) * pgx_pwm_tmr2_prescaler ) ) - 1 );
		
		PR2 = pgx_pwm_pr2_reg_value;										//		<<<===	TARGET!!!
		PGX_PWM_FLAG_SET_OK = 1;											// Set has configured pwm freq correctly
		
		//--------------------------------------------------
		#if ( PGIMX_PWM_1 == PGX_ENABLE )
			
			//	ENHANCED mode configuration
			#if ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF != SINGLE_OUT )
				SetOu   tputPWM1( PGX_PWM_1_OUT_CONF, PGX_PWM_1_OUT_MODE );
			#endif
			
			//	DUTYCYCLE re-calculating for new frequency
			if ( PGX_PWM_FLAG_1_DC_OK == 1 )
				pgx_pwm_dutycycle( PGX_PWM_1 , pgx_pwm_1_dutycycle_100 ); 
		#endif
			
		//--------------------------------------------------
		#if ( PGIMX_PWM_2 == PGX_ENABLE )

			//	ENHANCED mode configuration
			#if ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_2_OUT_CONF != SINGLE_OUT )
				SetOutputPWM2( PGX_PWM_2_OUT_CONF, PGX_PWM_2_OUT_MODE );
			#endif
			
			//	DUTYCYCLE re-calculating for new frequency			
			if ( PGX_PWM_FLAG_2_DC_OK == 1 ) 
				pgx_pwm_dutycycle( PGX_PWM_2 , pgx_pwm_2_dutycycle_100 );
		#endif

		//--------------------------------------------------		
		T2CONbits.TMR2ON = 1;											// Start PWM signal.
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_PWM , PGX_OK , PGX_ERROR_OK );
		#endif
		return PGX_OK;
	}
	//---[ END Pwm Set Frequency or Period ]---


	//---[ Pwm Dutycycle ]---
	_pgx_int8	pgx_pwm_dutycycle( _pgx_Uint8 pwm_id , _pgx_float pwm_dutycycle_percent ) {	//Called after pgx_pwm_set, because need (TMR2 Prescale Value) and time period
			
		if ( ( pwm_dutycycle_percent < PGX_PWM_DUTYCYCLE_MIN ) || ( pwm_dutycycle_percent > PGX_PWM_DUTYCYCLE_MAX ) ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_DUTYCYCLE_RANGE , PGX_ERROR_ERROR );
			#endif
			return PGX_NOK;
		}
		
		switch( pwm_id ) {
			//--------------------------------------------------
			#if ( PGIMX_PWM_1 == PGX_ENABLE )
				pgx_pwm_1_dutycycle_100 = pwm_dutycycle_percent;
				case PGX_PWM_1:
				{
					//	Calculation: PWM Duty Cycle = (CCPRXL:CCPXCON<5:4>) * TOSC * (TMR2 Prescale Value)
					//  Calculation: (CCPRXL:CCPXCON<5:4>) = PWM Duty Cycle / TOSC / (TMR2 Prescale Value)
					pgx_pwm_1_dutycycle = ( ( pgx_pwm_period * pwm_dutycycle_percent ) / 100 );
					pgx_pwm_1_dutycycle_reg = (_pgx_Uint16)( ( pgx_pwm_1_dutycycle * PGX_CLOCK * 1000000 ) / pgx_pwm_tmr2_prescaler );
					
					SetDCPWM1( pgx_pwm_1_dutycycle_reg );
					PGX_PWM_FLAG_1_DC_OK = 1;
					
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_PWM , PGX_OK , PGX_ERROR_OK );
					#endif
					return PGX_OK;
				}
			#endif
			
			//--------------------------------------------------
			#if ( PGIMX_PWM_2 == PGX_ENABLE )
				pgx_pwm_2_dutycycle_100 = pwm_dutycycle_percent;
				case PGX_PWM_2:
				{
					//	Calculation: PWM Duty Cycle = (CCPRXL:CCPXCON<5:4>) * TOSC * (TMR2 Prescale Value)
					//  Calculation: (CCPRXL:CCPXCON<5:4>) = PWM Duty Cycle / TOSC / (TMR2 Prescale Value)
					pgx_pwm_2_dutycycle = ( ( pgx_pwm_period * pwm_dutycycle_percent ) / 100 );
					pgx_pwm_2_dutycycle_reg = (_pgx_Uint16)( ( pgx_pwm_2_dutycycle * PGX_CLOCK * 1000000 ) / pgx_pwm_tmr2_prescaler );
						
					SetDCPWM2( pgx_pwm_2_dutycycle_reg );
					PGX_PWM_FLAG_2_DC_OK = 1;
					
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_PWM , PGX_OK , PGX_ERROR_OK );
					#endif
					return PGX_OK;
				}
			#endif
			
			//--------------------------------------------------
			default: {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_ID , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
		}
	}
	//---[ END Pwm Dutycycle ]---


	//---[ Pwm Start ]---
	_pgx_int8	pgx_pwm_start( _pgx_Uint8 pwm_id ) {
		
		if ( PGX_PWM_FLAG_SET_OK == 0 ) {
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_NOT_SET , PGX_ERROR_FATAL );
			#endif
			return PGX_NOK;
		}
		
		switch( pwm_id ) {
			//--------------------------------------------------
			#if ( PGIMX_PWM_1 == PGX_ENABLE )
				case PGX_PWM_1:
				{
					if ( PGX_PWM_FLAG_1_DC_OK == 0 )	{					// If dutycycle has NOT been calculated...
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_NOT_DC_1 , PGX_ERROR_FATAL );
						#endif
						return PGX_NOK;
					}	
					if ( ! PGX_PWM_FLAG_1_RUNNING ) {					// If PWM1 is NOT running...
						OpenPWM1( pgx_pwm_pr2_reg_value );
						PGX_PWM_FLAG_1_RUNNING = 1;
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_PWM , PGX_OK , PGX_ERROR_OK );
						#endif
						return PGX_OK;
					}
					else {
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_ALREADY_STARTED , PGX_ERROR_ERROR );
						#endif
						return PGX_NOK;
					}
				}
			#endif
			
			//--------------------------------------------------
			#if ( PGIMX_PWM_2 == PGX_ENABLE )
				case PGX_PWM_2:
				{
					if ( PGX_PWM_FLAG_2_DC_OK == 0 )	{					// If dutycycle has NOT been calculated...
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_NOT_DC_2 , PGX_ERROR_FATAL );
						#endif
						return PGX_NOK;
					}
					if ( ! PGX_PWM_FLAG_2_RUNNING ) {					// If PWM2 is NOT running...
						OpenPWM2( pgx_pwm_pr2_reg_value );
						PGX_PWM_FLAG_2_RUNNING = 1;
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_PWM , PGX_OK , PGX_ERROR_OK );
						#endif
						return PGX_OK;
					}
					else {
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_ALREADY_STARTED , PGX_ERROR_ERROR );
						#endif
						return PGX_NOK;
					}
				}
			#endif
			
			//--------------------------------------------------
			default: {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_ID , PGX_ERROR_ERROR );
				#endif
				return PGX_NOK;
			}
		}
	}
	//---[ END Pwm Start ]---


	//---[ Pwm Stop ]---
	#if ( PGX_PWM_STOP == PGX_INCLUDE )
		_pgx_int8	pgx_pwm_stop( _pgx_Uint8 pwm_id ) {
		
			switch( pwm_id ) {
				//--------------------------------------------------
				#if ( PGIMX_PWM_1 == PGX_ENABLE )
					case PGX_PWM_1:
					{
						if ( PGX_PWM_FLAG_1_RUNNING ) {						// If PWM1 is running...
							ClosePWM1( );
							PGX_PWM_FLAG_1_RUNNING = 0;
							#if PGX_ERROR_IS_ENABLE
								pgx_error_set( PGX_ERROR_PWM , PGX_OK , PGX_ERROR_OK );
							#endif
							return PGX_OK;
						}
						else {
							#if PGX_ERROR_IS_ENABLE
								pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_ALREADY_STOPPED , PGX_ERROR_ERROR );
							#endif
							return PGX_NOK;
						}	
					}
				#endif
				
				//--------------------------------------------------
				#if ( PGIMX_PWM_2 == PGX_ENABLE )
					case PGX_PWM_2:
					{
						if ( PGX_PWM_FLAG_2_RUNNING ) {						// If PWM2 is running...
							ClosePWM2( );
							PGX_PWM_FLAG_2_RUNNING = 0;
							#if PGX_ERROR_IS_ENABLE
								pgx_error_set( PGX_ERROR_PWM , PGX_OK , PGX_ERROR_OK );
							#endif
							return PGX_OK;
						} 
						else {
							#if PGX_ERROR_IS_ENABLE
								pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_ALREADY_STOPPED , PGX_ERROR_ERROR );
							#endif
							return PGX_NOK;
						}
					}
				#endif
				
				//--------------------------------------------------
				default: {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_ID , PGX_ERROR_ERROR );
					#endif
					return PGX_NOK;
				}
			}
		}
	#endif
	//---[ END Pwm Stop ]---


	//---[ Pwm Shutdown ]---
	#if ( PGX_PWM_SHUTDOWN == PGX_INCLUDE )
		_pgx_int8	pgx_pwm_shutdown( void ) {								// Stop output in fault condition in enhanced mode
		
			#if ( ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF != SINGLE_OUT ) ) || \
				( ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF != SINGLE_OUT ) )
				//--------------------------------------------------
				//	SHUTDOWN:					( Only available in the Enhanced mode and in Half-Bridge )
				if ( ECCP1ASbits.ECCPASE = 0 ) {
					ECCP1ASbits.ECCPASE = 1;
					if ( ECCP1ASbits.ECCPASE = 1 ) {
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_PWM , PGX_OK , PGX_ERROR_OK );
						#endif
						return PGX_OK;
					}
					else {
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_SHUTDOWN_FAILED , PGX_ERROR_FATAL );
						#endif
						return PGX_NOK;
					}
				}
			#endif
		}
	#endif
	//---[ END Pwm Shutdown ]---	

	//---[ Pwm Restart ]---
	#if ( PGX_PWM_RESTART == PGX_INCLUDE )
		_pgx_int8	pgx_pwm_restart( void ) {
		
			#if ( ( PGX_PWM_1_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_1_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF != SINGLE_OUT ) ) || \
				( ( PGX_PWM_2_ENHANCED == PGX_ENABLE ) && ( PGX_PWM_2_MODE == PGX_ENHANCED ) && ( PGX_PWM_1_OUT_CONF != SINGLE_OUT ) )
				//--------------------------------------------------
				//	RESTART AFTER SHUTDOWN:			( Only available in the Enhanced mode and in Half-Bridge )
				if ( ECCP1ASbits.ECCPASE = 1 ) {
					ECCP1ASbits.ECCPASE = 0;
					if ( ECCP1ASbits.ECCPASE = 0 ) {
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_PWM , PGX_OK , PGX_ERROR_OK );
						#endif
						return PGX_OK;
					}
					else {
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_RESTART_FAILED , PGX_ERROR_ERROR );
						#endif
						return PGX_NOK;
					}
				}
			#endif
		}
	#endif
	//---[ END Pwm Restart ]---	
	
	
	//---[ Pwm Resolution Max]---
	#if ( PGX_PWM_DC_RES_MAX == PGX_INCLUDE )
		_pgx_float	pgx_pwm_dc_res_max( void ) {
	
			#if ( ( PGIMX_PWM_1 == PGX_ENABLE ) || ( PGIMX_PWM_2 == PGX_ENABLE ) ) && ( PGIMX_PWM_DC_RESOLUTION_MAX_CALC == PGX_ENABLE )
				pgx_pwm_dutycycle_resolution_max = ( ( log10 ( ( PGX_CLOCK * 1000000 ) / pgx_pwm_freq ) ) / log10 ( 2.00 ) );
				if ( ( pgx_pwm_dutycycle_resolution_max > 1.00 ) && ( pgx_pwm_dutycycle_resolution_max <= 10.00 ) ) {
					return pgx_pwm_dutycycle_resolution_max;
				}
				else {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_PWM , PGX_PWM_ERROR_RES_MAX_OUT_OF_VALUE , PGX_ERROR_ERROR );
					#endif
					return PGX_NOK;
				}
			#endif
		}
	#endif
	//---[ END Pwm Resolution Max ]---
	
#endif






/*
---------------------------------------------------------------------------------------
28 PIN		Mod.PWM2	pin CCP2	(RB3||RC1)
			Mod.PWM1	pin CCP1	(RC2)
---------------------------------------------------------------------------------------			
40 PIN		Mod.PWM2	pin CCP2	(RB3||RC1)	come sul 28 pin
			Mod.PWM1	pin P1A		(RC2)		come sul 28 pin se usata singola uscita
						pin P1B		(RD5)
						pin P1C		(RD6)
						pin P1D		(RD7)
---------------------------------------------------------------------------------------
*/

/*
void SetOutputPWM1 (  unsigned char outputconfig, unsigned char outputmode );

outputconfig

	  SINGLE_OUT        single output

	  FULL_OUT_FWD      full-bridge output forward

	  HALF_OUT          half-bridge output

	  FULL_OUT_REV      full-bridge output reverse

outputmode

	  PWM_MODE_1          P1A and P1C active-high,
						  P1B and P1D active-high

	  PWM_MODE_2          P1A and P1C active-high,
						  P1B and P1D active-low

	  PWM_MODE_3          P1A and P1C active-low,
						  P1B and P1D active-high

	  PWM_MODE_4          P1A and P1C active-low,
						  P1B and P1D active-low
						  
						  
SetOutputPWM1( SINGLE_OUT, PWM_MODE_1 );

 */
 
 /*
	CCPR1L = pgx_pwm_1_dutycycle_reg >> 2;	//Msb Byte <9:2> of 10bit
	CCP1CONbits.DC1B1 = 0;					//Bit <1> of 10bit
	CCP1CONbits.DC1B0 = 0;					//Bit <0> of 10bit
	if ( pgx_pwm_1_dutycycle_reg & 0x0200 )	//Check bit 1
		CCP1CONbits.DC1B1 = 1;
	if ( pgx_pwm_1_dutycycle_reg & 0x0100 )	//Check bit 0
		CCP1CONbits.DC1B0 = 1;
*/













