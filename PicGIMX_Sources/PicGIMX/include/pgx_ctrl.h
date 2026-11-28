/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_ctrl.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
*/

/*!
	\file		pgx_ctrl.h
	\brief		Integer control: matrix gain (state feedback / MIMO) and a PID built on the same arithmetic.
	\attention	NOT COMPILED and NOT TESTED on a PIC yet (written 2026-11-25 on a machine without a toolchain).
	            It is checked only against the reference tests/ctrl/pgx_ctrl_ref.ps1, which repeats the same
	            integer arithmetic. See tests/ctrl/ for the test vectors and pgx_ctrl_selftest().
	            Integer only: no _pgx_float is used in this module.

	Arithmetic rules (identical in the reference):
	    - every 32 bit sum SATURATES (no wrap-around);
	    - a product int16 x int16 always fits int32 (|a*b| <= 2^30);
	    - rounding: acc = acc + 2^(shift-1), then acc >> shift (arithmetic shift, floor on negatives);
	      no rounding when shift = 0;
	    - shift is 0 .. 15.

	Matrix gain (pgx_ctrl_apply), for each output o:
	    acc = b[o] + sum_i( k[o*in+i] * x[i] );   u[o] = clamp( round(acc / 2^shift) , out_min , out_max )
	  With one output and in = 3 it is a state feedback u = K*x; with several outputs it is a MIMO gain.

	PID (pgx_ctrl_pid_step), per sample:
	    e      = sp - pv
	    integ  = clamp( integ + ki*e , out_min*2^shift , out_max*2^shift )     (anti-windup by clamping)
	    d      = prev_pv - pv                                                  (derivative on the measurement; 0 on the first sample)
	    u      = clamp( round( (kp*e + integ + kd*d) / 2^shift ) , out_min , out_max )
	  ki and kd already include the sampling period: the module has no notion of time, call it at a fixed rate.

	\todo		Build with XC8 and run pgx_ctrl_selftest() (tests/ctrl) in gpsim or on hardware: the module has never been compiled. Not covered yet: bumpless transfer, filtered derivative, output rate limit, state observer.
*/

#ifndef _PGIMX_CTRL_H_
	#define _PGIMX_CTRL_H_

	#ifdef PGX_CTRL_HOST
		#include "pgx_ctrl_host.h"		//types for a build on a PC (tests/ctrl)
	#endif

	#include "pgx_ctrl_setup_public.h"

	//---[ Matrix gain: ROM table, same style as pgx_ai_layer ]---
	typedef struct {
		_pgx_Uint8				in;			//!< Number of inputs (states).
		_pgx_Uint8				out;		//!< Number of outputs (actuators).
		const __rom _pgx_int16 *	k;			//!< Gains, row-major: k[o * in + i].
		const __rom _pgx_int32 *	b;			//!< Bias, one per output, already scaled (<< shift). 0 = no bias.
		_pgx_Uint8				shift;		//!< Right shift applied to the accumulator (0 .. 15).
		_pgx_int16				out_min;	//!< Lower output limit.
		_pgx_int16				out_max;	//!< Upper output limit.
	} pgx_ctrl_gain;

	//---[ PID state and parameters (RAM, so the gains can be tuned at run time) ]---
	typedef struct {
		_pgx_int16		kp;
		_pgx_int16		ki;
		_pgx_int16		kd;
		_pgx_Uint8		shift;				//!< 0 .. 15
		_pgx_int16		out_min;
		_pgx_int16		out_max;
		_pgx_int32		integ;				//!< Integrator, scaled << shift.
		_pgx_int16		prev_pv;
		_pgx_Uint8		primed;				//!< PGX_NO until the first sample (no derivative then).
	} pgx_ctrl_pid;

	#if ( PGIMX_CTRL == PGX_ENABLE )
		/*!
			\brief			Apply a matrix gain: u = clamp( round( (K*x + b) / 2^shift ) ).
			\param g		Gain table.
			\param x		Input vector, g->in elements.
			\param u		Output vector, g->out elements.
			\return			PGX_OK, or PGX_NOK on null pointers, zero size, shift > 15 or out_min > out_max.
		*/
		_pgx_Uint8	pgx_ctrl_apply			( const __rom pgx_ctrl_gain * g , const _pgx_int16 * x , _pgx_int16 * u );

		/*!
			\brief			Initialize a PID and clear its state.
			\return			PGX_OK, or PGX_NOK on a null pointer, shift > 15 or out_min > out_max.
		*/
		_pgx_Uint8	pgx_ctrl_pid_init		( pgx_ctrl_pid * p , _pgx_int16 kp , _pgx_int16 ki , _pgx_int16 kd , _pgx_Uint8 shift , _pgx_int16 out_min , _pgx_int16 out_max );

		//! Clear integrator and derivative memory (gains and limits are kept).
		void		pgx_ctrl_pid_reset		( pgx_ctrl_pid * p );

		/*!
			\brief			One PID sample.
				\param p		PID state (see pgx_ctrl_pid_init).
		\param sp		Setpoint.
			\param pv		Process value (measurement).
			\return			Control output, within [out_min, out_max].
		*/
		_pgx_int16	pgx_ctrl_pid_step		( pgx_ctrl_pid * p , _pgx_int16 sp , _pgx_int16 pv );
	#endif

#endif
