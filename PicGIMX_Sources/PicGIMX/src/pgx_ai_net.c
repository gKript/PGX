/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_ai_net.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers

	\file		pgx_ai_net.c
	\brief		Integer MLP inference. See pgx_ai_net.h for the layer formula.
	\attention	Not compiled with C18 and not tested on hardware yet.
	            Multiplications are done with explicit casts: C18 would truncate an int*int product to 16 bit.
*/

#include "pgx.h"
#include "pgx_ai_model.h"

#if ( PGIMX_AI_INPUT == PGX_ENABLE )

	#if ( PGX_AI_NUM_INPUTS > PGIMX_AI_MAX_CHANNELS )
		#error "The model needs more inputs than PGIMX_AI_MAX_CHANNELS (pgx_ai_input_setup_public.h)"
	#endif

	//---[ Ping-pong activation buffers ]---
	static pgx_ai_out_t	pgx_ai_buf_a[ PGX_AI_MAX_WIDTH ];
	static pgx_ai_out_t	pgx_ai_buf_b[ PGX_AI_MAX_WIDTH ];

	//---[ One layer: x (in elements) -> y (out elements) ]---
	static void pgx_ai_net_layer		( const __rom pgx_ai_layer * L , const pgx_ai_out_t * x , pgx_ai_out_t * y );

	static void pgx_ai_net_layer( const __rom pgx_ai_layer * L , const pgx_ai_out_t * x , pgx_ai_out_t * y ) {
		_pgx_Uint8		o;
		_pgx_Uint8		i;
		_pgx_int32		acc;
		_pgx_int32		half;
		_pgx_Uint16		base;

		for( o = 0; o < L->out; o++ ) {
			acc = L->b[ o ];
			base = (_pgx_Uint16) o * (_pgx_Uint16) L->in;
			for( i = 0; i < L->in; i++ ) {
				#if ( PGIMX_AI_OUT_BITS == 8 )
					//|x|,|w| <= 127: the product fits in 16 bit, so the 8x8 hardware multiply is enough.
					acc += (_pgx_int16) x[ i ] * (_pgx_int16) L->w[ base + i ];
				#else
					acc += (_pgx_int32) x[ i ] * (_pgx_int32) L->w[ base + i ];
				#endif
			}
			if( L->shift > 0 ) {
				half = (_pgx_int32) 1 << ( L->shift - 1 );
				acc += half;
			}
			acc >>= L->shift;						//arithmetic shift
			if( ( L->relu == PGX_YES ) && ( acc < 0 ) ) {
				acc = 0;
			}
			if( acc > PGX_AI_OUT_MAX ) {
				acc = PGX_AI_OUT_MAX;
			}
			if( acc < -PGX_AI_OUT_MAX ) {
				acc = -PGX_AI_OUT_MAX;
			}
			y[ o ] = (pgx_ai_out_t) acc;
		}
	}

	//---[ Whole network ]---
	_pgx_Uint8 pgx_ai_net_infer( const pgx_ai_out_t * in , pgx_ai_out_t * scores ) {
		_pgx_Uint8				l;
		_pgx_Uint8				o;
		_pgx_Uint8				best;
		const pgx_ai_out_t *		src;
		pgx_ai_out_t *			dst;
		const __rom pgx_ai_layer *	L;

		src = in;
		for( l = 0; l < PGX_AI_NUM_LAYERS; l++ ) {
			L = &PGX_AI_LAYERS[ l ];
			dst = ( ( l & 1 ) == 0 ) ? pgx_ai_buf_a : pgx_ai_buf_b;
			pgx_ai_net_layer( L , src , dst );
			src = dst;
		}

		//src now points to the last layer output (PGX_AI_NUM_CLASSES elements)
		best = 0;
		for( o = 1; o < PGX_AI_NUM_CLASSES; o++ ) {
			if( src[ o ] > src[ best ] ) {
				best = o;
			}
		}
		if( scores != 0 ) {
			for( o = 0; o < PGX_AI_NUM_CLASSES; o++ ) {
				scores[ o ] = src[ o ];
			}
		}
		return( best );
	}

#endif

