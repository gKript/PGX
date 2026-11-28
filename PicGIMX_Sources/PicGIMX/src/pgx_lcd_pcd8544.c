//
// pgx_lcd_pcd8544.c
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

/*!		\file			pgx_lcd_pcd8544.c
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

#if ( PGIMX_LCD_PCD8544 == PGX_ENABLE )

	#if ( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PGX_HS_PG PGX_HS_MSG This file is compiling.
	#endif

	#if ( PGIMX_FONT == PGX_ENABLE )
		struct pgx_font_config fxy;
	#endif

	void pgx_lcd_pcd8544_init( void ) {
		PGX_LCD_PCD8544_CE_TRIS			= PGX_OUT;
		PGX_LCD_PCD8544_DC_TRIS			= PGX_OUT;
		PGX_LCD_PCD8544_BACKLIGHT_TRIS	= PGX_OUT;
		PGX_LCD_PCD8544_RST_TRIS			= PGX_OUT;
		
		// #if	(sotto compilazione selettiva)
			// PGX_LCD_PCD8544_VDD_TRIS	= PGX_OUT;
		// #endif
		
		//
		PGX_SPI_SDI_TRIS					= PGX_IN;
		PGX_SPI_SDO_TRIS					= PGX_OUT;
		PGX_SPI_SCK_TRIS					= PGX_OUT;
		PGX_SPI_SS_TRIS					= PGX_IN;
		//
		PGX_LCD_PCD8544_CE				= PGX_HIGH;
		//
		//pgx_spi_open( PGX_SPI_1, PGX_SPI_MASTER_FOSC_16, MODE_00, SMPEND );
		pgx_delay_msec( 15 );
		pgx_lcd_pcd8544_send( PGX_PCD8544_COMMAND , PGX_PCD8544_FUNCTION + 0x01 );
		pgx_lcd_pcd8544_send( PGX_PCD8544_COMMAND , PGX_PCD8544_EXT_SET_VOP + 0x40 );
		pgx_lcd_pcd8544_send( PGX_PCD8544_COMMAND , PGX_PCD8544_EXT_TEMP_CONTROL + 0x02 );
		pgx_lcd_pcd8544_send( PGX_PCD8544_COMMAND , PGX_PCD8544_EXT_BIAS_CONTROL + 0x03 );
		pgx_lcd_pcd8544_send( PGX_PCD8544_COMMAND , PGX_PCD8544_FUNCTION + 0x00 );
		pgx_lcd_pcd8544_send( PGX_PCD8544_COMMAND , PGX_PCD8544_CONFIGURATION + 0x04 );
		pgx_lcd_pcd8544_backlight( PGX_OFF );
		pgx_delay_msec( 2 );
		pgx_lcd_pcd8544_clear( 0 );
		pgx_delay_msec( 2 );
	}

	void pgx_lcd_pcd8544_reset( void ) {
		//Reset low within 30[ms], or before, Vdd go high.
		PGX_LCD_PCD8544_RST_TRIS	= PGX_OUT;
		pgx_delay_msec( 1 );
		PGX_LCD_PCD8544_RST		= PGX_LOW;
		pgx_delay_msec( 150 );
		PGX_LCD_PCD8544_RST		= PGX_HIGH;
	}
	
	#if ( PGIMX_FONT == PGX_ENABLE )
		void pgx_lcd_pcd8544_font_select( rom const _pgx_Uint8 * font ) {
			fxy.width	= font[ 0 ];
			fxy.height	= font[ 1 ];
			fxy.mask	= font[ 2 ];
			fxy.font	= font;
		}
	#endif	

	void pgx_lcd_pcd8544_send( _pgx_Uint8 dc , _pgx_Uint8 chr ) {
		
//		pgx_spi_open( PGX_LCD_PCD8544_SPI_PORT , PGX_LCD_PCD8544_SPI_SYNC_MODE , PGX_LCD_PCD8544_SPI_BUS_MODE , PGX_LCD_PCD8544_SPI_SMP_PHASE );
		pgx_spi_open( PGX_SPI_0, PGX_SPI_MASTER_FOSC_16, MODE_00, SMPEND );
		
		PGX_LCD_PCD8544_CE	= 0;
		if ( dc == PGX_PCD8544_DATA )
			PGX_LCD_PCD8544_DC = 1;
		else if ( dc == PGX_PCD8544_COMMAND )
			PGX_LCD_PCD8544_DC = 0;
		putcSPI( chr );
		PGX_LCD_PCD8544_CE	= 1;
//		pgx_spi_close( PGX_LCD_PCD8544_SPI_PORT );
		pgx_spi_close( PGX_SPI_0 );
	}

	void pgx_lcd_pcd8544_clear( _pgx_Uint8 wb ) {
		_pgx_Uint16 n;
		_pgx_Uint8 bg;
		if( wb )
			bg = 0xFF;
		else
			bg = 0x00;
		pgx_lcd_pcd8544_set_pos( 0 , 0 );
		for( n = 0 ; n < 504 ; n++ ) {
			pgx_lcd_pcd8544_send( PGX_PCD8544_DATA , bg );
		}
	}

	#if ( PGIMX_FONT == PGX_ENABLE )
		#if ( PGX_PROJECT_STATE == PGX_DEBUG )
			#warning	PGX_HS_PG PGX_HS_MSG The font functions is compiling too.
		#endif
		// void pgx_lcd_pcd8544_send_char( _pgx_Uint8 character ) {
			// _pgx_Uint8 column = 0;
			// character = character - 0x20; 						// 0x20 is the first element of the array
			// for( column = 0 ; column < fxy.width ; column++ ) {			// Pass through each column
				// pgx_lcd_pcd8544_send( PGX_PCD8544_DATA , fxy.font[ ( _pgx_int16 ) character * fxy.width + column + 2 ] );
			// }
			// pgx_lcd_pcd8544_send( PGX_PCD8544_DATA , 0x00 ); 							// Send a colon (1 byte) as space
		// }

		// void pgx_lcd_pcd8544_send_string_rom( rom _pgx_int8 * string ) {
			// while( *string ) {
				// pgx_lcd_pcd8544_send_char( *string );
				// string++;
			// }
		// }		
		
		void pgx_lcd_pcd8544_send_char( _pgx_Uint8 character ) {
			_pgx_Uint8 column = 0;
			character = character - 0x20; 											// 0x20 is the first element of the array
			
			if( !fxy.mask ) {
				for( column = 0 ; column < fxy.width  ; column++ ) {				// Pass through each column
					pgx_lcd_pcd8544_send( PGX_PCD8544_DATA , fxy.font[ (_pgx_int16)character * fxy.width + column + 3 ] );
				}
			}
			if( fxy.mask ) {
				for( column = 0 ; column < ( fxy.width + 1 ) ; column++ ) {			// Pass through each column
					if( ( ( 0x01 << column ) & fxy.font[ (_pgx_int16)character * ( fxy.width + 1 ) + 3 ] ) ) {
						pgx_lcd_pcd8544_send( PGX_PCD8544_DATA , fxy.font[ (_pgx_int16)character * ( fxy.width + 1 ) + column + 4 ] );
					}
				}
			}
			
			// for( column = 0 ; column < ( fxy.width + 1 ) ; column++ ) {			// Pass through each column
				// if( fxy.mask && ( ( 0x01 << column ) & fxy.font[ (_pgx_int16)character * ( fxy.width + 1 ) + 3 ] ) ) {
					// pgx_lcd_pcd8544_send( PGX_PCD8544_DATA , fxy.font[ (_pgx_int16)character * ( fxy.width + 1 ) + column + 4 ] );
				// }
				// if( !fxy.mask ) {
					// pgx_lcd_pcd8544_send( PGX_PCD8544_DATA , fxy.font[ (_pgx_int16)character * fxy.width + column + 3 ] );
				// }
			// }
			
			pgx_lcd_pcd8544_send( PGX_PCD8544_DATA , 0x00 ); 				// Send a colon (1 byte) as space
		}

		void pgx_lcd_pcd8544_send_string_rom( rom _pgx_int8 * string ) {
			while( *string ) {
				pgx_lcd_pcd8544_send_char( *string );
				string++;
			}
		}

//----------------------------------------------------------------------------
		void pgx_lcd_pcd8544_send_string( _pgx_int8 * string ) {
			while( *string ) {
				pgx_lcd_pcd8544_send_char( *string );
				string++;
			}
		}

		
//----------------------------------------------------------------------------
		void pgx_lcd_pcd8544_write_pint( _pgx_Uint8 x , _pgx_Uint8 y , const rom far _pgx_int8  * Format , _pgx_int16 Val ) {
			_pgx_int8 Str[ 16 ];
			pgx_lcd_pcd8544_set_pos( x , y );
			sprintf( Str , Format , Val );
			pgx_lcd_pcd8544_send_string( Str );
		}

		
//----------------------------------------------------------------------------
		void pgx_lcd_pcd8544_write_pfloat( _pgx_Uint8 x , _pgx_Uint8 y , const rom far _pgx_int8  *Format , float Flt ) {
			_pgx_int8 Str[ 16 ];
			pgx_lcd_pcd8544_set_pos( x , y );
			sprintf( Str , Format , Flt );
			pgx_lcd_pcd8544_send_string( Str );
		}


		void pgx_lcd_pcd8544_write_pchar( _pgx_Uint8 x , _pgx_Uint8 y , const rom far _pgx_int8  * Format , _pgx_int8 chr ) {
			_pgx_int8 Str[ 16 ];
			pgx_lcd_pcd8544_set_pos( x , y );
			sprintf( Str , Format , chr );
			pgx_lcd_pcd8544_send_string( Str );
		}


	#endif    	

	void pgx_lcd_pcd8544_backlight( _pgx_int8 flag ) {
		if ( flag )
			PGX_LCD_PCD8544_BACKLIGHT = PGX_ON;
		else
			PGX_LCD_PCD8544_BACKLIGHT = PGX_OFF;
	}

	void pgx_lcd_pcd8544_set_pos( _pgx_Uint8 x , _pgx_Uint8 y ) {
		pgx_lcd_pcd8544_send( PGX_PCD8544_COMMAND , PGX_PCD8544_ADDRESS_X + x );
		pgx_lcd_pcd8544_send( PGX_PCD8544_COMMAND , PGX_PCD8544_ADDRESS_Y + y );
	}
	
	// #if	(sotto compilazione selettiva)
	//void pgx_lcd_pcd8544_power( _pgx_Uint8 status ) {
	//PGX_LCD_PCD8544_VDD
	// }
	//#endif
	
#endif


//while (!DataRdySPI()); to add???


