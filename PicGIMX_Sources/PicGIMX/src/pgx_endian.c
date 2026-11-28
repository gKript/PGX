//
#include "pgx.h"

#if ( PGIMX_ENDIAN == PGX_ENABLE )

	#if	( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif
	
	//---[ Endian 8 - Byte ]---
	_pgx_Uint8 pgx_endian_byte( _pgx_Uint8 pgx_byte ) {
		//--------------------------------------------------------------------------
		return( ( ( pgx_byte << 4 ) & 0xF0 ) | ( ( pgx_byte >> 4 ) & 0x0F ) );
	}

	//---[ Endian 16 - Word ]---
	_pgx_Uint16 pgx_endian_word( _pgx_Uint16 pgx_word ) {
		//--------------------------------------------------------------------------
		return( ( ( pgx_word << 8 ) & 0xFF00 ) | ( ( pgx_word >> 8 ) & 0x00FF ) );
	}
	
	//---[ Endian 24 - ShortLong ]---
	_pgx_Uint24 pgx_endian_24( _pgx_Uint24 pgx_shortlong ) {
		//--------------------------------------------------------------------------
		return( ( ( pgx_shortlong << 16 ) & 0xFF0000 ) | ( ( pgx_shortlong >> 16 ) & 0x0000FF ));
	}

	//---[ Endian 32 - Double Word ]---
	_pgx_Uint32 pgx_endian_double_word( _pgx_Uint32 pgx_double_word ) {
		//--------------------------------------------------------------------------
		return( ( ( pgx_double_word << 24 ) & 0xFF000000 ) | ( ( pgx_double_word >> 24 ) & 0x000000FF ) |
				( ( pgx_double_word <<  8 ) & 0x00FF0000 ) | ( ( pgx_double_word >>  8 ) & 0x0000FF00 ) );
	}

#endif
 
 
