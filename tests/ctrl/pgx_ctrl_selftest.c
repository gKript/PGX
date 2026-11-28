/*
	File name :		pgx_ctrl_selftest.c
	Project :		PicGim

	\brief		Reruns the vectors of pgx_ctrl_test_vectors.h through the C code and compares bit for bit.
	            Not compiled yet (see pgx_ctrl.h).
*/

#ifndef PGX_CTRL_HOST
	#include "pgx.h"
#endif
#include "pgx_ctrl.h"
#include "pgx_ctrl_selftest.h"
#include "pgx_ctrl_test_vectors.h"

#define PGX_CTRL_ST_MAX_IN		4		//largest n_in among the cases
#define PGX_CTRL_ST_MAX_OUT		2		//largest n_out among the cases

_pgx_Uint16 pgx_ctrl_selftest_fail;

static pgx_ctrl_pid		pgx_ctrl_st_pid;
static _pgx_int16		pgx_ctrl_st_x[ PGX_CTRL_ST_MAX_IN ];
static _pgx_int16		pgx_ctrl_st_u[ PGX_CTRL_ST_MAX_OUT ];

_pgx_Uint8 pgx_ctrl_selftest( void ) {
	_pgx_Uint8				c;
	_pgx_Uint8				s;
	_pgx_Uint8				i;
	_pgx_Uint8				o;
	_pgx_Uint16				row;
	_pgx_int16				out;
	pgx_ctrl_gain			g;
	const __rom pgx_ctrl_pid_case *	pc;
	const __rom pgx_ctrl_mv_case *	mc;

	pgx_ctrl_selftest_fail = 0;

	//---[ PID cases: open loop replay ]---
	for( c = 0; c < PGX_CTRL_NUM_PID_CASES; c++ ) {
		pc = &PGX_CTRL_PID_CASES[ c ];
		if( pgx_ctrl_pid_init( &pgx_ctrl_st_pid , pc->kp , pc->ki , pc->kd , pc->shift , pc->out_min , pc->out_max ) != PGX_OK ) {
			pgx_ctrl_selftest_fail = 0x3000 | c;
			return( PGX_NOK );
		}
		for( s = 0; s < pc->n; s++ ) {
			out = pgx_ctrl_pid_step( &pgx_ctrl_st_pid , pc->sp[ s ] , pc->pv[ s ] );
			if( out != pc->out[ s ] ) {
				pgx_ctrl_selftest_fail = 0x1000 | ( (_pgx_Uint16) c << 8 ) | s;
				return( PGX_NOK );
			}
		}
	}

	//---[ Gain cases ]---
	for( c = 0; c < PGX_CTRL_NUM_MV_CASES; c++ ) {
		mc = &PGX_CTRL_MV_CASES[ c ];
		g.in = mc->n_in;
		g.out = mc->n_out;
		g.k = mc->k;
		g.b = mc->b;
		g.shift = mc->shift;
		g.out_min = mc->out_min;
		g.out_max = mc->out_max;
		for( s = 0; s < mc->n; s++ ) {
			row = (_pgx_Uint16) s * mc->n_in;
			for( i = 0; i < mc->n_in; i++ ) {
				pgx_ctrl_st_x[ i ] = mc->x[ row + i ];
			}
			if( pgx_ctrl_apply( &g , pgx_ctrl_st_x , pgx_ctrl_st_u ) != PGX_OK ) {
				pgx_ctrl_selftest_fail = 0x3100 | c;
				return( PGX_NOK );
			}
			row = (_pgx_Uint16) s * mc->n_out;
			for( o = 0; o < mc->n_out; o++ ) {
				if( pgx_ctrl_st_u[ o ] != mc->u[ row + o ] ) {
					pgx_ctrl_selftest_fail = 0x2000 | ( (_pgx_Uint16) c << 8 ) | s;
					return( PGX_NOK );
				}
			}
		}
	}
	return( PGX_OK );
}
