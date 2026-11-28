		//
// pgx_external_memory.c
//
// PicGim  -  Generic Information Manager for Pic 18 / 24 family uControllers 
// Version 0.5-x
// AsYntote - SkyMatrix
//
/*#############################################################################

	Copyright (C) 2002 - 2014 
	Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	This file is part of PicGim library.

	PicGim is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.

	PicGim is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with picGim; if not, write to the Free Software
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

#############################################################################*/

/*!		\file			pgx_external_memory.c
		\version		0.5-0
		\date			2002 - 2014
		\brief			
		\details		
		\author			Danilo Zannoni (AsYntote)
		\author			Corrado Tumiati (SkyMatrix)
		\copyright		Released under the terms of the GNU General Public License v2<BR>
						[ http://gkript.org/gk_gpl_v2.php ]
*/

#include "pgx.h"

#if ( PGIMX_EXTERNAL_MEMORY == PGX_ENABLE )

	#if ( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PGX_HS_PG PGX_HM_EXT_MEM This file is compiling.
	#endif

	//----------------------------------------------------------------------------
	//	WARNING!	Block '0' is reserved by the system for internal operations.
	//				However, it is possible to have access to all the complete
	//				memory, but some features will no longer be available.
	//				See define PGIMX_EXTERNAL_MEMORY_ADDRESSING_PROTECTED in
	//				"pgx_external_memory_setup_public.h" file.
	//----------------------------------------------------------------------------
	// All operations are performed at the current address;
	// it is initialized as follows:
	// Block	= 0x01		( as PGIMX_EXTERNAL_MEMORY_FIRST_FREE_BLOCK define in
	//						  pgx_external_memory.h file, but it must be modified
	//						  only if one knows what one is doing )
	// Sector	= 0x00
	// Page		= 0x00
	// Byte		= 0x00
	// It is possible to modify it using the dedicated functions.
	//----------------------------------------------------------------------------
	// Before any write operation, memory must be erased;
	// those functions are tagged with AUTOERASE_NO.
	// Some functions do not need, because erase is internally executed;
	// yhose functions are tagged with AUTOERASE-YES.
	//----------------------------------------------------------------------------
	//
	// =============================
	// Memory Map - MX25L4005:
	// =============================
	//    8      16   16     256
	//    BLK    SEC  PAG    Byte
	//    8bit   4bit 4bit   8bit
	// -----------------------------	
	// 0000.0000|0000|0000|0000.0000
	// -----------------------------
	//     8    * 16 * 16 *   256   * 8[bit] = 4.194.304	= 4[Mb]		//ok
	// -----------------------------
	// #1[BLK] = #16[SEC]
	// #1[SEC] = #16[PAG]
	// #1[PAG] = #256[Byte]
	//
	//----------------------------------------------------------------------------
	//
	// =============================
	// Memory Map - MX25L6406:
	// =============================
	//    128    16   16     256
	//    BLK    SEC  PAG    Byte
	//    8bit   4bit 4bit   8bit
	// -----------------------------	
	// 0000.0000|0000|0000|0000.0000
	// -----------------------------
	//    128   * 16 * 16 *   256   * 8[bit] = 67.108.864 = 64[Mb]	//ok
	// -----------------------------
	// #1[BLK] = #16[SEC]
	// #1[SEC] = #16[PAG]
	// #1[PAG] = #256[Byte]
	//
	//----------------------------------------------------------------------------
	//	Adr_H = Block  Address;
	//	Adr_M = Sector + Page Address;
	//	Adr_L = Byte  Address;
	//----------------------------------------------------------------------------
	//	H  M  L
	//	00 00 00
	//	BB SP bb
	//----------------------------------------------------------------------------
	//	WEL (bit 1 in Status Register):	Write Enable Latch... to set before erase/write
	//	WIP (bit 0 in Status Register):	Write in Progress...  to check after erase/write
	//----------------------------------------------------------------------------

	#if ( PGIMX_EXTERNAL_MEMORY_TECNOLOGY == PGX_TECNOLOGY_SPI )
		//---[ Global Declaration ]---
		_pgx_Uint8 Adr_H;
		_pgx_Uint8 Adr_M;
		_pgx_Uint8 Adr_L;
		_pgx_Uint8 pgx_external_memory_page_buffer[ PGIMX_EXTERNAL_MEMORY_PAGE_SIZE ];	//internal use
		//---[ End Global Declaration ]---
		
		
		//---[ Init ]---
		void pgx_external_memory_init( void ) {
			//--------------------------------------------------
			PGX_EXTERNAL_MEMORY_CS_TRIS		= PGX_OUT;
			PGX_SPI_SCK_TRIS					= PGX_OUT;
			PGX_SPI_SDO_TRIS					= PGX_OUT;
			PGX_SPI_SDI_TRIS					= PGX_IN;
			//PGX_SPI_SS_TRIS				= PGX_IN;
			
			Adr_H = PGIMX_EXTERNAL_MEMORY_FIRST_FREE_BLOCK;	//First available block for user's operations
			Adr_M = 0x00;									//Sector + Page
			Adr_L = 0x00;									//Byte
		}
		//---[ End Init ]---
		
				
		//---[ Set Address ]---
		_pgx_Uint8 pgx_external_memory_set_address( _pgx_Uint8 Target , _pgx_Uint8 New_Address ) {
			//--------------------------------------------------
			//     BLK     SC   PG     BYTE
			// |0000.0000|0000|0000|0000.0000|
			//--------------------------------------------------
			switch( Target ) {
				case PGX_EXTERNAL_MEMORY_SET_ADDRESS_BLOCK : {
					// The first block #0 is system reserved for:
					// pgx_external_memory_erase_page() and
					// pgx_external_memory_overwrite_byte()
					#if ( PGIMX_EXTERNAL_MEMORY_ADDRESSING_PROTECTED == PGX_YES )
						if( New_Address < PGIMX_EXTERNAL_MEMORY_FIRST_FREE_BLOCK ) {
							//todo: set error PGX_EXTERNAL_MEMORY_ERROR_WRONG_ADDRESS_BLOCK
							return( PGX_NOK );
						}
					#endif
					Adr_H = New_Address;
					return( PGX_OK );
				}
				case PGX_EXTERNAL_MEMORY_SET_ADDRESS_SECTOR : {
					if ( New_Address > 0x0F ) {
						//todo: set error PGX_EXTERNAL_MEMORY_ERROR_WRONG_ADDRESS_SECTOR
						return ( PGX_NOK );
					}
					Adr_M = ( ( New_Address << 4 ) + ( Adr_M & 0x0F ) );	//Adr_M = sssspppp ( s = sector; p = page )
					return( PGX_OK );
				}
				case PGX_EXTERNAL_MEMORY_SET_ADDRESS_PAGE : {
					if( New_Address > 0x0F ) {
						//todo: set error PGX_EXTERNAL_MEMORY_ERROR_WRONG_ADDRESS_PAGE
						return ( PGX_NOK );
					}
					Adr_M = ( ( Adr_M & 0xF0 ) + New_Address );	//Adr_M = sssspppp
					return( PGX_OK );
				}
				case PGX_EXTERNAL_MEMORY_SET_ADDRESS_BYTE : {
					Adr_L = New_Address;
					return ( PGX_OK );
				}
			}
			//todo: set error PGX_EXTERNAL_MEMORY_ERROR_WRONG_ADDRESS_UNDEFINED
			return( PGX_NOK );
		}
		//---[ End Set Address ]---
		
		
		//---[ Set Address Full ]---
			_pgx_Uint8 pgx_external_memory_set_address_full( _pgx_Uint8 N_Block , _pgx_Uint8 N_Sector , _pgx_Uint8 N_Page , _pgx_Uint8 N_Byte ) {
			//--------------------------------------------------
			//     BLK     SC   PG     BYTE
			// |0000.0000|0000|0000|0000.0000|
			//--------------------------------------------------
			if( N_Block > PGIMX_EXTERNAL_MEMORY_FIRST_FREE_BLOCK ) {
				//todo: set error PGX_EXTERNAL_MEMORY_ERROR_WRONG_ADDRESS_BLOCK
				return( PGX_NOK );
			}
			if( N_Sector > 0x0F ) {
				//todo: set error PGX_EXTERNAL_MEMORY_ERROR_WRONG_ADDRESS_SECTOR
				return( PGX_NOK );
			}
			if( N_Page > 0x0F ) {
				//todo: set error PGX_EXTERNAL_MEMORY_ERROR_WRONG_ADDRESS_PAGE
				return( PGX_NOK );
			}
			Adr_H = N_Block;
			Adr_M = ( ( N_Sector << 4 ) + N_Page );	//Adr_M = sssspppp ( s = sector; p = page )
			Adr_L = N_Byte;
			//todo: set error
			return( PGX_OK );
		}
		//---[ End Set Address Full ]---
		
		
		//---[ Write Page ]---
		_pgx_Uint8 pgx_external_memory_write_page( _pgx_Uint8 * Buff_Pag_To_Write ) {
			//--------------------------------------------------
			//	AUTOERASE_NO
			//--------------------------------------------------
			//	Before write, page must be erased by:
			//	pgx_external_memory_erase_page, or
			//	pgx_external_memory_erase_sector, or
			//	pgx_external_memory_erase_chip !
			//--------------------------------------------------
			_pgx_Uint16 iwp0;	//do while _pgx_Uint8...

			pgx_spi_open( PGX_SPI_0, PGX_SPI_MASTER_FOSC_64, MODE_00, SMPEND );
			
            PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_WRITE_ENABLE );
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_WRITE_PAGE );
			putcSPI( Adr_H );
			putcSPI( Adr_M );
			putcSPI( 0x00 );
			
			for( iwp0 = 0; iwp0 < PGIMX_EXTERNAL_MEMORY_PAGE_SIZE; iwp0++ ) {
				putcSPI( *( Buff_Pag_To_Write + (_pgx_Uint8)iwp0 ) );
			}
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			pgx_external_memory_busy( PGX_BLOCKING );
			pgx_spi_close( PGX_SPI_0 );
			return( PGX_DONE );
		}
		//---[ END Write Page ]---


		//---[ Read Page ]---
		_pgx_Uint8 pgx_external_memory_read_page( _pgx_Uint8 * Buff_Pag_To_Read ){
			//--------------------------------------------------
			_pgx_Uint16 irp0;

			pgx_spi_open( PGX_SPI_0, PGX_SPI_MASTER_FOSC_64, MODE_00, SMPEND );
			
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_READ_DATA );
			putcSPI( Adr_H );
			putcSPI( Adr_M );
			putcSPI( 0x00 );
			for( irp0 = 0; irp0 < PGIMX_EXTERNAL_MEMORY_PAGE_SIZE; irp0++ ) {
				*( Buff_Pag_To_Read + (_pgx_Uint8)irp0 ) = ReadSPI();
			}
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			pgx_spi_close( PGX_SPI_0 );
			return( PGX_DONE );
		}
		//---[ END Read Page ]---
		
		
		//---[ Erase Page ]---
		#if ( PGIMX_EXTERNAL_MEMORY_ADDRESSING_PROTECTED == PGX_YES )
			_pgx_Uint8 pgx_external_memory_erase_page( void ) {
				//--------------------------------------------------
				//	pgx_external_memory_page_buffer is shared,
				//	then it must be released free before return
				//--------------------------------------------------
				_pgx_Uint8 idx_page;
				
				_pgx_Uint8 save_Adr_H;
				_pgx_Uint8 save_Adr_M;
				
				save_Adr_H = Adr_H;						//save original address
				save_Adr_M = Adr_M;
				
				Adr_H = 0x00;							//set to block #0 ( system reserved );
				Adr_M = 0x00;							//set to sector #0, page #0
				pgx_external_memory_erase_sector( );	
				
				for( idx_page = 0; idx_page < 16; idx_page++ ) {		//copy sector: all #16 page of a actual sector to system sector #0
					Adr_H = save_Adr_H;					//Restore original address
					Adr_M = save_Adr_M;
					Adr_M &= 0xF0;						//reset page address
					Adr_M += idx_page;					//select idx_page page
					pgx_external_memory_read_page( pgx_external_memory_page_buffer );
					Adr_H = 0x00;						//go to temp system block
					Adr_M = 0x00;						//reset sector and page address
					Adr_M += idx_page;					//select idx_page page (only nibble on the right)
					pgx_external_memory_write_page( pgx_external_memory_page_buffer );		
				}
				
				Adr_H = save_Adr_H;						//restore original address
				Adr_M = save_Adr_M;
				pgx_external_memory_erase_sector( );		//erase original sector
					
				for( idx_page = 0; idx_page < 16; idx_page++ ) {		//restore #15 (16-1) page original excluded
					Adr_H = 0x00;						//go to temp system block
					Adr_M = 0x00;						//reset sector and page address
					Adr_M += idx_page;					//select idx_page page (only nibble on the right)
					if( ( Adr_M & 0x0F ) != ( save_Adr_M & 0x0F ) ) {
						pgx_external_memory_read_page( pgx_external_memory_page_buffer );
						Adr_H = save_Adr_H;				//Restore original address
						Adr_M = save_Adr_M;
						Adr_M &= 0xF0;					//reset page address
						Adr_M += idx_page;				//select next page
						pgx_external_memory_write_page( pgx_external_memory_page_buffer );		
					}
				}
				Adr_H = save_Adr_H;						//Restore original address before return
				Adr_M = save_Adr_M;
				return( PGX_DONE );
			}
		#endif
		//---[ END Erase Page ]---		
		
		
		//---[ Erase Sector ]---
 		_pgx_Uint8 pgx_external_memory_erase_sector( void ) {
			//--------------------------------------------------
			pgx_spi_open( PGX_SPI_0, PGX_SPI_MASTER_FOSC_64, MODE_00, SMPEND );
			
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_WRITE_ENABLE );
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_ERASE_SECTOR );
			putcSPI( Adr_H );
			putcSPI( Adr_M );
			putcSPI( 0x00 );
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			pgx_external_memory_busy( PGX_BLOCKING );
			pgx_spi_close( PGX_SPI_0 );
			return( PGX_DONE );
		}
		//---[ END Erase Sector ]---

		
		//---[ Erase Block ]---
		_pgx_Uint8 pgx_external_memory_erase_block( void ) {
			//--------------------------------------------------
			pgx_spi_open( PGX_SPI_0, PGX_SPI_MASTER_FOSC_64, MODE_00, SMPEND );
			
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_WRITE_ENABLE );
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			pgx_delay( 1 , PGX_MSEC );
			
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_ERASE_BLOCK );
			putcSPI( Adr_H );
			putcSPI( 0x00 );
			putcSPI( 0x00 );
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			pgx_external_memory_busy( PGX_BLOCKING );
			pgx_spi_close( PGX_SPI_0 );
			return( PGX_DONE );
		}
		//---[ END Erase Block ]---


		//---[ Erase Chip  ]---
		_pgx_Uint8 pgx_external_memory_erase_chip( void ) {
			//--------------------------------------------------
			pgx_spi_open( PGX_SPI_0, PGX_SPI_MASTER_FOSC_64, MODE_00, SMPEND );
			
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;	
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_WRITE_ENABLE );
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			pgx_delay( 1 , PGX_MSEC );
			
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;	
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_ERASE_CHIP );
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			pgx_external_memory_busy( PGX_BLOCKING );
			pgx_spi_close( PGX_SPI_0 );
			return( PGX_DONE );
		}
		//---[ END Erase Chip  ]---

		
		//---[ Write Page ]---
		_pgx_Uint8 pgx_external_memory_write_byte( _pgx_Uint8 Byte_To_Write ) {
			//--------------------------------------------------
			//	AUTOERASE_NO
			//--------------------------------------------------
			//	Before write, memory must be erased by:
			//	pgx_external_memory_erase_page, or
			//	pgx_external_memory_erase_sector, or
			//	pgx_external_memory_erase_chip !
			//--------------------------------------------------
			pgx_spi_open( PGX_SPI_0, PGX_SPI_MASTER_FOSC_64, MODE_00, SMPEND );
			
            PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_WRITE_ENABLE );
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_WRITE_PAGE );
			putcSPI( Adr_H );
			putcSPI( Adr_M );
			putcSPI( Adr_L );
			putcSPI( Byte_To_Write );
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			pgx_external_memory_busy( PGX_BLOCKING );
			pgx_spi_close( PGX_SPI_0 );
			return( PGX_DONE );
		}
		//---[ END Write Page ]---


		//---[ Write Byte ]---	
		#if ( PGIMX_EXTERNAL_MEMORY_ADDRESSING_PROTECTED == PGX_YES )
			_pgx_Uint8 pgx_external_memory_overwrite_byte( _pgx_Uint8 Byte_To_Write ) {
				//--------------------------------------------------
				//	AUTOERASE_YES
				//--------------------------------------------------
				//	pgx_external_memory_page_buffer is shared,
				//	then it must be released free before return
				//--------------------------------------------------
				_pgx_Uint8 idx_page;
				
				_pgx_Uint8 save_Adr_H;
				_pgx_Uint8 save_Adr_M;
				
				save_Adr_H = Adr_H;						//save original address
				save_Adr_M = Adr_M;
				
				pgx_external_memory_read_page( pgx_external_memory_page_buffer );
				pgx_external_memory_page_buffer[ Adr_L ] = Byte_To_Write;
				//free pgx_external_memory_page_buffer saving it in system reserved "00 01 xx" (BB SP bb)
				Adr_H = 0x00;							//set to block #0 ( system reserved );
				Adr_M = 0x10;							//set to sector #0, page #1
				pgx_external_memory_erase_sector();
				pgx_external_memory_write_page( pgx_external_memory_page_buffer );
				Adr_H = save_Adr_H;						//set original address
				Adr_M = save_Adr_M;
				pgx_external_memory_erase_page( );		//"pgx_external_memory_page_buffer" wil be destroied!
				Adr_H = 0x00;							//set to block #0 ( system reserved );
				Adr_M = 0x10;							//set to sector #0, page #1
				pgx_external_memory_read_page( pgx_external_memory_page_buffer );
				Adr_H = save_Adr_H;						//set original address
				Adr_M = save_Adr_M;
				pgx_external_memory_write_page( pgx_external_memory_page_buffer );
				// Adr_H = save_Adr_H;					//Restore original address before return
				// Adr_M = save_Adr_M;

				#if ( PGIMX_EXTERNAL_MEMORY_WRITE_BYTE_VERIFY == PGX_ENABLE )
					if( Byte_To_Write == pgx_external_memory_read_byte( ) ) {
					//todo: set error 
					return( PGX_OK );
					}
					else {
						//todo: set error 
						return( PGX_NOK );
					}
				#endif
				return( PGX_DONE );
			#endif
		}
		//---[ END Write Byte ]---
		
		
		//---[ Read Byte ]---
		_pgx_Uint8 pgx_external_memory_read_byte( void ) {
			//--------------------------------------------------
			_pgx_Uint8 Byte_To_Read;

			pgx_spi_open( PGX_SPI_0, PGX_SPI_MASTER_FOSC_64, MODE_00, SMPEND );
			
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_READ_DATA );
			putcSPI( Adr_H );
			putcSPI( Adr_M );
			putcSPI( Adr_L );
			Byte_To_Read = ReadSPI();
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			pgx_spi_close( PGX_SPI_0 );
			//todo: set error 
			return( Byte_To_Read );
		}
		//---[ END Read Byte ]---

		
		//---[ Wait Busy Check ]---
		_pgx_Uint8 pgx_external_memory_busy( _pgx_Uint8 Blocking ) {
			//--------------------------------------------------
			// Blocking		---> Blocking = PGX_LOCKING			( Wait until no more busy, and return status PGX_BUSY || PGX_READY )
			// NON Blocking ---> Blocking = PGX_NOT_LOCKING		( No wait and returns busy status PGX_BUSY || PGX_READY )
			// Device can be busy only on Program/Erase/Write access
			//--------------------------------------------------
			_pgx_Uint8 Wip_Temp;
			
			pgx_spi_open( PGX_SPI_0, PGX_SPI_MASTER_FOSC_64, MODE_00, SMPEND );
			PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_READ_STATUS_REG );
			
			do {
				Wip_Temp = ReadSPI();
				Wip_Temp &= 0b00000001;				// Waiting and checking for WIP bit of Status-Register: 1 = busy, 0 = idle
				if ( Blocking == PGX_NOT_BLOCKING ) {
					PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
					if( Wip_Temp == 1 )
						return( PGX_BUSY );			// If busy
					else
						return( PGX_READY );
				}
			} while( Wip_Temp );
			
			PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			pgx_spi_close( PGX_SPI_0 );
			return( PGX_READY );
		}
		//---[ END Wait Busy Check ]---
		
		
	#endif	/* PGX_TECNOLOGY_SPI */
	
	#if ( PGIMX_EXTERNAL_MEMORY_TECNOLOGY == PGX_TECNOLOGY_I2C )
	
/*		//---[  ]---
		void pgx_ ( void ) {
			//--------------------------------------------------
			
			// Asy's code here...

		}
		//---[ END   ]---
*/

	#endif	/* PGX_TECNOLOGY_I2C */
#endif	





















		// _pgx_Uint8 pgx_external_memory_overwrite_byte( _pgx_Uint8 Byte_To_Write ) {
			// //--------------------------------------------------
			// pgx_external_memory_read_page( pgx_external_memory_page_buffer );
			// pgx_external_memory_page_buffer[ Adr_L ] = Byte_To_Write;
			// //--------------------------------------------------
			// // Before write a page, must erase sector => save sector, no page...
			// //--------------------------------------------------
			// pgx_external_memory_erase_sector( );
			// pgx_external_memory_write_page( pgx_external_memory_page_buffer );

			// if ( ( Verify_W == PGX_VERIFY ) && ( Byte_To_Write == pgx_external_memory_read_byte( ) ) ) {
				// //todo: set error 
				// return( PGX_OK );
			// }
			// else {
				// //todo: set error 
				// return( PGX_NOK );	//correggere se no verify
			// }
		// }
		// //---[ END Write Byte ]---
		
		
		// //---[ Read Byte ]---
		// _pgx_Uint8 pgx_external_memory_read_byte( void ) {
			// //--------------------------------------------------
			// _pgx_Uint8 Byte_To_Read;

			// pgx_spi_open( PGX_SPI_0, PGX_SPI_MASTER_FOSC_64, MODE_00, SMPEND );
			
			// PGX_EXTERNAL_MEMORY_CS = PGX_LOW;
			// putcSPI( PGX_EXTERNAL_MEMORY_COMMAND_READ_DATA );
			// putcSPI( Adr_H );
			// putcSPI( Adr_M );
			// putcSPI( Adr_L );
			// Byte_To_Read = ReadSPI();
			// PGX_EXTERNAL_MEMORY_CS = PGX_HIGH;
			
			// pgx_spi_close( PGX_SPI_0 );
			// //todo: set error 
			// return( Byte_To_Read );
		// }
		// //---[ END Read Byte ]---
		
		
		