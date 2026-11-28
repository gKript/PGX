/*
	File name :		pgx_ctrl_host.h
	Project :		PicGim

	\brief		Types and constants of PicGIMX needed by pgx_ctrl, for a build on a PC (-DPG_CTRL_HOST).
	            Not used when building for a PIC.
*/

#ifndef _PGIMX_CTRL_HOST_H_
	#define _PGIMX_CTRL_HOST_H_

	#include <stdint.h>

	typedef int16_t		_pgx_int16;
	typedef int32_t		_pgx_int32;
	typedef uint8_t		_pgx_Uint8;
	typedef uint16_t	_pgx_Uint16;

	#define PGX_OK			1
	#define PGX_NOK			0
	#define PGX_YES			1
	#define PGX_NO			0
	#define PGX_ENABLE		1
	#define PGX_DISABLE		0

	#define __rom
#endif
