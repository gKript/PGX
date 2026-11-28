/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_ai_input.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers

	\file		pgx_ai_input.c
	\brief		Integer normalization of sensor inputs. See pgx_ai_input.h for the formula.
	\attention	Not compiled with C18 and not tested on hardware yet.
*/

#include "pgx.h"

#if ( PGIMX_AI_INPUT == PGX_ENABLE )

	static _pgx_Uint16	pgx_ai_input_clamp_raw	( const __rom pgx_ai_channel_cfg * c , _pgx_Uint16 raw , _pgx_Uint8 * saturated );
	static pgx_ai_out_t	pgx_ai_input_convert		( const __rom pgx_ai_channel_cfg * c , _pgx_Uint16 raw );

	//---[ Clamp raw into [in_min, in_max] ]---
	static _pgx_Uint16	pgx_ai_input_clamp_raw( const __rom pgx_ai_channel_cfg * c , _pgx_Uint16 raw , _pgx_Uint8 * saturated ) {
		*saturated = PGX_NO;
		if( raw < c->in_min ) {
			*saturated = PGX_YES;
			return( c->in_min );
		}
		if( raw > c->in_max ) {
			*saturated = PGX_YES;
			return( c->in_max );
		}
		return( raw );
	}

	//---[ Linear map of an already clamped raw value ]---
	static pgx_ai_out_t	pgx_ai_input_convert( const __rom pgx_ai_channel_cfg * c , _pgx_Uint16 raw ) {
		_pgx_Uint32	prod;
		_pgx_Uint16	diff;
		_pgx_Uint32	value;

		diff = raw - c->in_min;							//0 .. (in_max - in_min) <= 65535
		prod = (_pgx_Uint32) diff * (_pgx_Uint32) c->scale;	//max 65535 * 65535 < 2^32
		value = prod >> c->shift;						//0 .. 2*OUT_MAX (+ rounding)
		if( value > ( 2UL * PGX_AI_OUT_MAX ) ) {
			value = 2UL * PGX_AI_OUT_MAX;				//guard against rounding overflow
		}
		return( (pgx_ai_out_t) ( (_pgx_int32) value - PGX_AI_OUT_MAX ) );
	}

	//---[ Normalize n channels ]---
	_pgx_Uint8 pgx_ai_input_normalize( const __rom pgx_ai_channel_cfg * cfg , const _pgx_Uint16 * raw , const _pgx_Uint8 * ok , pgx_ai_out_t * out , pgx_ai_flags * flags , _pgx_Uint8 n ) {
		_pgx_Uint8	i;
		_pgx_Uint8	sat;
		_pgx_Uint16	clamped;

		if( ( cfg == 0 ) || ( raw == 0 ) || ( ok == 0 ) || ( out == 0 ) || ( flags == 0 ) ) {
			return( PGX_NOK );
		}
		if( ( n < 1 ) || ( n > PGIMX_AI_MAX_CHANNELS ) ) {
			return( PGX_NOK );
		}

		flags->fault_mask = 0;
		flags->sat_mask = 0;

		for( i = 0; i < n; i++ ) {
			if( cfg[ i ].enabled != PGX_YES ) {
				out[ i ] = cfg[ i ].fallback;		//disabled: fallback, no bit set
				continue;
			}
			if( ok[ i ] != PGX_OK ) {
				out[ i ] = cfg[ i ].fallback;		//sensor fault
				flags->fault_mask |= (_pgx_Uint16) ( (_pgx_Uint16) 1 << i );
				continue;
			}
			clamped = pgx_ai_input_clamp_raw( &cfg[ i ] , raw[ i ] , &sat );
			if( sat == PGX_YES ) {
				flags->sat_mask |= (_pgx_Uint16) ( (_pgx_Uint16) 1 << i );
			}
			out[ i ] = pgx_ai_input_convert( &cfg[ i ] , clamped );
		}
		return( PGX_OK );
	}

#endif
