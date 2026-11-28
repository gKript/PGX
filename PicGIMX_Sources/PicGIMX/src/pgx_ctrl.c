/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_ctrl.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers

	\file		pgx_ctrl.c
	\brief		Integer control: matrix gain and PID. See pgx_ctrl.h for the formulas.
	\attention	NOT COMPILED and NOT TESTED on a PIC yet. Multiplications use explicit casts: C18/XC8 would
	            truncate an int*int product to 16 bit. Right shifts of negative values must be arithmetic
	            (they are on XC8; it is implementation defined in ISO C).
*/

#ifndef PGX_CTRL_HOST
	#include "pgx.h"
#endif
#include "pgx_ctrl.h"

#if ( PGIMX_CTRL == PGX_ENABLE )

	#define PGX_CTRL_I32_MAX						( 2147483647L )
	#define PGX_CTRL_I32_MIN						( -2147483647L - 1L )
	#define PGX_CTRL_SHIFT_MAX					15

	static _pgx_int32	pgx_ctrl_sat_add			( _pgx_int32 a , _pgx_int32 b );
	static _pgx_int32	pgx_ctrl_clamp			( _pgx_int32 v , _pgx_int32 lo , _pgx_int32 hi );
	static _pgx_int32	pgx_ctrl_shift_round		( _pgx_int32 acc , _pgx_Uint8 shift );

	//---[ Saturating 32 bit sum ]---
	static _pgx_int32 pgx_ctrl_sat_add( _pgx_int32 a , _pgx_int32 b ) {
		if( b > 0 ) {
			if( a > ( PGX_CTRL_I32_MAX - b ) ) {
				return( PGX_CTRL_I32_MAX );
			}
		} else {
			if( a < ( PGX_CTRL_I32_MIN - b ) ) {
				return( PGX_CTRL_I32_MIN );
			}
		}
		return( a + b );
	}

	static _pgx_int32 pgx_ctrl_clamp( _pgx_int32 v , _pgx_int32 lo , _pgx_int32 hi ) {
		if( v < lo ) {
			return( lo );
		}
		if( v > hi ) {
			return( hi );
		}
		return( v );
	}

	//---[ Round and shift right (arithmetic) ]---
	static _pgx_int32 pgx_ctrl_shift_round( _pgx_int32 acc , _pgx_Uint8 shift ) {
		if( shift > 0 ) {
			acc = pgx_ctrl_sat_add( acc , (_pgx_int32) 1 << ( shift - 1 ) );
		}
		return( acc >> shift );
	}

	//---[ Matrix gain ]---
	_pgx_Uint8 pgx_ctrl_apply( const __rom pgx_ctrl_gain * g , const _pgx_int16 * x , _pgx_int16 * u ) {
		_pgx_Uint8		o;
		_pgx_Uint8		i;
		_pgx_Uint16		base;
		_pgx_int32		acc;

		if( ( g == 0 ) || ( x == 0 ) || ( u == 0 ) || ( g->k == 0 ) ) {
			return( PGX_NOK );
		}
		if( ( g->in == 0 ) || ( g->out == 0 ) || ( g->shift > PGX_CTRL_SHIFT_MAX ) || ( g->out_min > g->out_max ) ) {
			return( PGX_NOK );
		}

		for( o = 0; o < g->out; o++ ) {
			acc = 0;
			if( g->b != 0 ) {
				acc = g->b[ o ];
			}
			base = (_pgx_Uint16) o * (_pgx_Uint16) g->in;
			for( i = 0; i < g->in; i++ ) {
				acc = pgx_ctrl_sat_add( acc , (_pgx_int32) g->k[ base + i ] * (_pgx_int32) x[ i ] );
			}
			acc = pgx_ctrl_shift_round( acc , g->shift );
			u[ o ] = (_pgx_int16) pgx_ctrl_clamp( acc , g->out_min , g->out_max );
		}
		return( PGX_OK );
	}

	//---[ PID ]---
	_pgx_Uint8 pgx_ctrl_pid_init( pgx_ctrl_pid * p , _pgx_int16 kp , _pgx_int16 ki , _pgx_int16 kd , _pgx_Uint8 shift , _pgx_int16 out_min , _pgx_int16 out_max ) {
		if( p == 0 ) {
			return( PGX_NOK );
		}
		if( ( shift > PGX_CTRL_SHIFT_MAX ) || ( out_min > out_max ) ) {
			return( PGX_NOK );
		}
		p->kp = kp;
		p->ki = ki;
		p->kd = kd;
		p->shift = shift;
		p->out_min = out_min;
		p->out_max = out_max;
		pgx_ctrl_pid_reset( p );
		return( PGX_OK );
	}

	void pgx_ctrl_pid_reset( pgx_ctrl_pid * p ) {
		if( p == 0 ) {
			return;
		}
		p->integ = 0;
		p->prev_pv = 0;
		p->primed = PGX_NO;
	}

	_pgx_int16 pgx_ctrl_pid_step( pgx_ctrl_pid * p , _pgx_int16 sp , _pgx_int16 pv ) {
		_pgx_int32		e;
		_pgx_int32		d;
		_pgx_int32		scale;
		_pgx_int32		acc;

		e = (_pgx_int32) sp - (_pgx_int32) pv;					//|e| <= 65535
		scale = (_pgx_int32) 1 << p->shift;						//1 .. 32768

		p->integ = pgx_ctrl_sat_add( p->integ , (_pgx_int32) p->ki * e );
		p->integ = pgx_ctrl_clamp( p->integ , (_pgx_int32) p->out_min * scale , (_pgx_int32) p->out_max * scale );

		d = 0;
		if( p->primed == PGX_YES ) {
			d = (_pgx_int32) p->prev_pv - (_pgx_int32) pv;
		}

		acc = pgx_ctrl_sat_add( (_pgx_int32) p->kp * e , p->integ );	//|kp*e| <= 32768*65535 < 2^31
		acc = pgx_ctrl_sat_add( acc , (_pgx_int32) p->kd * d );
		acc = pgx_ctrl_shift_round( acc , p->shift );

		p->prev_pv = pv;
		p->primed = PGX_YES;
		return( (_pgx_int16) pgx_ctrl_clamp( acc , p->out_min , p->out_max ) );
	}

#endif
