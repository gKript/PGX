//

#ifndef _PGIMX_ENDIAN_H_
	#define _PGIMX_ENDIAN_H_

	#if ( PGIMX_ENDIAN == PGX_ENABLE )
			
		_pgx_Uint8 	pgx_endian_byte				( _pgx_Uint8  pgx_byte );
		_pgx_Uint16 	pgx_endian_word				( _pgx_Uint16 pgx_word );
		_pgx_Uint24 	pgx_endian_24				( _pgx_Uint24 pgx_shortlong );
		_pgx_Uint32 	pgx_endian_double_word		( _pgx_Uint32 pgx_double_word );
		
	#endif
#endif


