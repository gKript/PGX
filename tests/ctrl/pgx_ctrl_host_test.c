/*
	File name :		pgx_ctrl_host_test.c
	Project :		PicGim

	\brief		PC build of the pgx_ctrl self test. Needs any C99 compiler (gcc, clang, MSVC).

	From the PicGim folder:
	    gcc -std=c99 -Wall -Wextra -DPG_CTRL_HOST -Itests/ctrl -IPicGIMX_Sources/PicGIMX/include \
	        tests/ctrl/pgx_ctrl_host_test.c tests/ctrl/pgx_ctrl_selftest.c PicGIMX_Sources/PicGIMX/src/pgx_ctrl.c -o ctrl_test
	    ./ctrl_test        ->  PASS / FAIL 0x....
	Not compiled yet (no compiler on the machine where this was written).
*/

#include <stdio.h>
#include "pgx_ctrl.h"
#include "pgx_ctrl_selftest.h"

int main( void ) {
	if( pgx_ctrl_selftest() == PGX_OK ) {
		printf( "PASS\n" );
		return( 0 );
	}
	printf( "FAIL 0x%04X\n" , (unsigned) pgx_ctrl_selftest_fail );
	return( 1 );
}
