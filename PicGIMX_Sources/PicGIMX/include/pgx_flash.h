//

#ifndef _PGIMX_FLASH_H_
	#define _PGIMX_FLASH_H_

	#if ( PGIMX_FLASH == PGX_ENABLE )
			
		// sono nel .h del processore
		// extern volatile near unsigned char       	TABLAT;
		// extern volatile near unsigned short long 	TBLPTR;
		// extern volatile near unsigned char       	TBLPTRL;
		// extern volatile near unsigned char       	TBLPTRH;
		// extern volatile near unsigned char       	TBLPTRU;
	
		void	pgx_flash_execute					( void );
		void	pgx_flash_set_table_pointer			( _pgx_Uint32 pgx_ptr_address );
		void	pgx_flash_read						( _pgx_Uint32 pgx_address_start, _pgx_Uint32 pgx_byte_number, _pgx_Uint8 *pgx_buffer_read );
		void	pgx_flash_erase						( _pgx_Uint32 pgx_address_start, _pgx_Uint16 pgx_erase_block_number );
		void	pgx_flash_write_word					( _pgx_Uint32 pgx_address_word, _pgx_Uint16 pgx_data );
		void	pgx_flash_write_block				( _pgx_Uint32 pgx_address_start, _pgx_Uint16 pgx_write_block_number, _pgx_Uint8 * pgx_buffer_write );
		
	#endif
#endif


