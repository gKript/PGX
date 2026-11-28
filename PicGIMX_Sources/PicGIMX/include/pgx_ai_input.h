/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_ai_input.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers

	\file		pgx_ai_input.h
	\brief		Normalization of heterogeneous sensor inputs into a fixed-width vector for an AI model.
	\attention	Not a public file. Parameters per channel come from the model exported by Gim (SYNC/COMM_CONTRACT.md, section 4).
	            Integer only: no _pgx_float is used in this module.

	Conversion for one channel (signed output, OUT_MAX = 2^(OUT_BITS-1) - 1):
	    diff = raw - in_min          (raw is clamped to [in_min, in_max] first)
	    out  = ((diff * scale) >> shift) - OUT_MAX
	    scale = ceil( 2*OUT_MAX * 2^shift / (in_max - in_min) ), computed by Gim with the largest shift in 0..16 that keeps scale <= 65535.
	    (ceil, not floor: otherwise in_max would map to OUT_MAX-1.)
	    Result range: -OUT_MAX .. +OUT_MAX.
*/

#ifndef _PGIMX_AI_INPUT_H_
	#define _PGIMX_AI_INPUT_H_

	#include "pgx_ai_input_setup_public.h"

	#if ( PGIMX_AI_OUT_BITS == 8 )
		typedef signed char		pgx_ai_out_t;		//!< explicit signed: C18 plain char is unsigned
		#define PGX_AI_OUT_MAX							127
	#elif ( PGIMX_AI_OUT_BITS == 16 )
		typedef _pgx_int16		pgx_ai_out_t;
		#define PGX_AI_OUT_MAX							32767
	#else
		#error "PGIMX_AI_OUT_BITS must be 8 or 16 (pgx_ai_input_setup_public.h)"
	#endif

	#if ( ( PGIMX_AI_MAX_CHANNELS < 1 ) || ( PGIMX_AI_MAX_CHANNELS > 16 ) )
		#error "PGIMX_AI_MAX_CHANNELS must be between 1 and 16"
	#endif

	//---[ Per-channel configuration (ROM table exported by Gim) ]---
	typedef struct {
		_pgx_Uint16		in_min;			//!< Lowest expected raw value (training range).
		_pgx_Uint16		in_max;			//!< Highest expected raw value (training range). Must be > in_min.
		_pgx_Uint16		scale;			//!< Precomputed multiplier (see file header).
		_pgx_Uint8		shift;			//!< Right shift applied after the multiplication.
		pgx_ai_out_t		fallback;		//!< Output used when the channel is in fault or disabled.
		_pgx_Uint8		enabled;		//!< PGX_YES = active, PGX_NO = forced to fallback without setting fault bit.
	} pgx_ai_channel_cfg;

	//---[ Result flags (one bit per channel) ]---
	typedef struct {
		_pgx_Uint16		fault_mask;		//!< Bit i set: channel i reported a sensor fault by the driver.
		_pgx_Uint16		sat_mask;		//!< Bit i set: channel i raw value was outside [in_min, in_max] and was saturated.
	} pgx_ai_flags;

	#if ( PGIMX_AI_INPUT == PGX_ENABLE )
		/*!
			\brief			Normalize n channels into the output vector.
			\param cfg		Pointer to the n channel configurations.
			\param raw		Raw values read by the sensor drivers, one per channel.
			\param ok		Driver status per channel: PGX_OK = valid, PGX_NOK = sensor fault.
			\param out		Output vector, n elements.
			\param flags	Receives fault_mask and sat_mask. Cleared at the beginning of the call.
			\param n		Number of channels (1 .. PGIMX_AI_MAX_CHANNELS).
			\return			PGX_OK, or PGX_NOK on invalid arguments.
		*/
		_pgx_Uint8	pgx_ai_input_normalize				( const __rom pgx_ai_channel_cfg * cfg , const _pgx_Uint16 * raw , const _pgx_Uint8 * ok , pgx_ai_out_t * out , pgx_ai_flags * flags , _pgx_Uint8 n );
	#endif

#endif
