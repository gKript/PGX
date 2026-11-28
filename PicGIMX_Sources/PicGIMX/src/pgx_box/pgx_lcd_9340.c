//
// pgx_pgx_lcd_9340.c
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

/*!		\file			pgx_pgx_lcd_9340.c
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

#if ( PGIMX_LCD_9340 == PGX_ENABLE )

	#if ( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PGX_HS_PG PGX_HS_MSG This file is compiling.
	#endif

	void pgx_lcd_9340_init( void ) {
		PGX_LCD_9340_CS_TRIS			= PGX_OUT;
		PGX_LCD_9340_RST_TRIS		= PGX_OUT;
		PGX_LCD_9340_RS_TRIS			= PGX_OUT;
		PGX_SPI_SDI_TRIS				= PGX_IN;
		PGX_SPI_SDO_TRIS				= PGX_OUT;
		PGX_SPI_SCK_TRIS				= PGX_OUT;
//		PGX_SPI_SS_TRIS				= PGX_IN;
		PGX_LCD_9340_BACKLIGHT_TRIS	= PGX_OUT;
		pgx_spi_open( PGX_SPI_0 , PGX_SPI_MASTER_FOSC_16 , MODE_00 , SMPEND );
		pgx_delay_msec( 20 );
		PGX_LCD_9340_CS	= 0;
		PGX_LCD_9340_RST	= 0;
		pgx_delay_msec( 20 );
		PGX_LCD_9340_RST	= 1;
		pgx_lcd_9340_WR_command_8( 0xCB );
		pgx_lcd_9340_WR_data_8( 0x39 );
		pgx_lcd_9340_WR_data_8( 0x2C );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0x34 );
		pgx_lcd_9340_WR_data_8( 0x02 );
		pgx_lcd_9340_WR_command_8( 0xCF );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0XC1 );
		pgx_lcd_9340_WR_data_8( 0X30 );
		pgx_lcd_9340_WR_command_8( 0xE8 );
		pgx_lcd_9340_WR_data_8( 0x85 );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0x78 );
		pgx_lcd_9340_WR_command_8( 0xEA );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_command_8( 0xED );
		pgx_lcd_9340_WR_data_8( 0x64 );
		pgx_lcd_9340_WR_data_8( 0x03 );
		pgx_lcd_9340_WR_data_8( 0X12 );
		pgx_lcd_9340_WR_data_8( 0X81 );
		pgx_lcd_9340_WR_command_8( 0xF7 );
		pgx_lcd_9340_WR_data_8( 0x20 );
		pgx_lcd_9340_WR_command_8( 0xC0 );               //Power control
		pgx_lcd_9340_WR_data_8( 0x23 );                  //VRH[5:0]
		pgx_lcd_9340_WR_command_8( 0xC1 );               //Power control
		pgx_lcd_9340_WR_data_8( 0x10 );                  //SAP[2:0];BT[3:0]
		pgx_lcd_9340_WR_command_8( 0xC5 );               //VCM control
		pgx_lcd_9340_WR_data_8( 0x3e );                  //
		pgx_lcd_9340_WR_data_8( 0x28 );
		pgx_lcd_9340_WR_command_8( 0xC7 );               //VCM control2
		pgx_lcd_9340_WR_data_8( 0x86 );                  //--
		//---------------------------------------------------------
		pgx_lcd_9340_WR_command_8( 0x36 );               //Memory Access Control ORIGINALE!
		//pgx_lcd_9340_WR_Command_8( 0x37 );             //Memory Access Control
		pgx_lcd_9340_WR_data_8( 0x48 );                  //valore originale              DAL BASSO VERSO L'ALTO
		//pgx_lcd_9340_WR_Data_8( 0xC8 );                //valore di altro sorgente      DALL'ALTO VERSO IL BASSO
		//---------------------------------------------------------
		pgx_lcd_9340_WR_command_8( 0x3A );
		pgx_lcd_9340_WR_data_8( 0x55 );                  //16bit Format
		pgx_lcd_9340_WR_command_8( 0xB1 );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0x18 );
		pgx_lcd_9340_WR_command_8( 0xB6 );               //Display Function Control
		pgx_lcd_9340_WR_data_8( 0x08 );
		pgx_lcd_9340_WR_data_8( 0x82 );
		pgx_lcd_9340_WR_data_8( 0x27 );
		pgx_lcd_9340_WR_command_8( 0xF2 );               //3Gamma Function Disable
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_command_8( 0x26 );               //Gamma curve selected
		pgx_lcd_9340_WR_data_8( 0x01 );
		pgx_lcd_9340_WR_command_8( 0xE0 );               //Set Gamma
		pgx_lcd_9340_WR_data_8( 0x0F );
		pgx_lcd_9340_WR_data_8( 0x31 );
		pgx_lcd_9340_WR_data_8( 0x2B );
		pgx_lcd_9340_WR_data_8( 0x0C );
		pgx_lcd_9340_WR_data_8( 0x0E );
		pgx_lcd_9340_WR_data_8( 0x08 );
		pgx_lcd_9340_WR_data_8( 0x4E );
		pgx_lcd_9340_WR_data_8( 0xF1 );
		pgx_lcd_9340_WR_data_8( 0x37 );
		pgx_lcd_9340_WR_data_8( 0x07 );
		pgx_lcd_9340_WR_data_8( 0x10 );
		pgx_lcd_9340_WR_data_8( 0x03 );
		pgx_lcd_9340_WR_data_8( 0x0E );
		pgx_lcd_9340_WR_data_8( 0x09 );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_command_8( 0XE1 );               //Set Gamma
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0x0E );
		pgx_lcd_9340_WR_data_8( 0x14 );
		pgx_lcd_9340_WR_data_8( 0x03 );
		pgx_lcd_9340_WR_data_8( 0x11 );
		pgx_lcd_9340_WR_data_8( 0x07 );
		pgx_lcd_9340_WR_data_8( 0x31 );
		pgx_lcd_9340_WR_data_8( 0xC1 );
		pgx_lcd_9340_WR_data_8( 0x48 );
		pgx_lcd_9340_WR_data_8( 0x08 );
		pgx_lcd_9340_WR_data_8( 0x0F );
		pgx_lcd_9340_WR_data_8( 0x0C );
		pgx_lcd_9340_WR_data_8( 0x31 );
		pgx_lcd_9340_WR_data_8( 0x36 );
		pgx_lcd_9340_WR_data_8( 0x0F );
		pgx_lcd_9340_WR_command_8( 0x11 );               //Exit Sleep
		pgx_delay_msec( 120 );
		pgx_lcd_9340_WR_command_8( 0x29 );               //Display on
		pgx_lcd_9340_WR_command_8( 0x2c );
		PGX_LCD_9340_CS	= 1;
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_WR_command_8( unsigned char cmd ) {
		//
		PGX_LCD_9340_RS = 0;
		PGX_LCD_9340_CS = 0;
		putcSPI( cmd );
		PGX_LCD_9340_CS = 1;
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_WR_command_16( unsigned char cmd_1 , unsigned char cmd_0 ) {
		//
		PGX_LCD_9340_RS = 0;
		PGX_LCD_9340_CS = 0;
		putcSPI( cmd_1 );
		PGX_LCD_9340_CS = 1;
		//
		pgx_delay_usec( 10 );
		//
		PGX_LCD_9340_CS = 0;
		putcSPI( cmd_0 );
		PGX_LCD_9340_CS = 1;
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_WR_command_16INT( unsigned int icmd ) {
		//
		PGX_LCD_9340_RS = 0;
		PGX_LCD_9340_CS = 0;
		pgx_lcd_9340_WR_command_8( icmd >> 8 );
		pgx_lcd_9340_WR_command_8( icmd );
		PGX_LCD_9340_CS = 1;
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_WR_data_8( unsigned char data ) {
		//
		PGX_LCD_9340_RS = 1;
		PGX_LCD_9340_CS = 0;
		putcSPI( data );
		PGX_LCD_9340_CS = 1;
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_WR_data_16( unsigned char data1 , unsigned char data0 ) {
		//
		PGX_LCD_9340_RS = 1;
		PGX_LCD_9340_CS = 0;
		putcSPI( data1 );
		PGX_LCD_9340_CS = 1;
		//
		pgx_delay_usec( 10 );
		//
		PGX_LCD_9340_CS = 0;
		putcSPI( data0 );
		PGX_LCD_9340_CS = 1;
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_WR_data_16INT( unsigned int idato ) {
		//
		pgx_lcd_9340_WR_data_8( idato >> 8 );
		pgx_lcd_9340_WR_data_8( idato );
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_reset( void ) {
		//
		PGX_LCD_9340_RST = 1;
		pgx_delay_msec( 1 );
		PGX_LCD_9340_RST = 0;
		pgx_delay_msec( 10 );
		PGX_LCD_9340_RST = 1;
		pgx_delay_msec( 120 );
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_sleep( void ) {
		//
		pgx_lcd_9340_WR_command_8( 0x28 );                       //Display off
		pgx_delay_msec( 20 );
		pgx_lcd_9340_WR_command_8( 0x10 );                       //Enter Sleep mode
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_exitsleep( void ) {
		//
		pgx_lcd_9340_WR_command_8( 0x11 );                               //Exit Sleep
		pgx_delay_msec( 120 );
		pgx_lcd_9340_WR_command_8( 0x29 );                               //Display on
		pgx_lcd_9340_WR_command_8( 0x2c );
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_disp_single_color( unsigned char DH , unsigned char DL ) {
		//
		unsigned int i , j;
		pgx_lcd_9340_set_pos( 0 , 0 );
		for ( i = 0; i < 320; i++ ) {
			for ( j = 0; j < 240; j++ ) {
				pgx_lcd_9340_WR_command_16( DH , DL );
			}
		}
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_prova_imm( void ) {
		//
		int i , j;
		pgx_lcd_9340_address_set( 0 , 239 , 0 , 319 );

		//pgx_lcd_9340_WR_Command_8( 0x2C ); WR MEM
		//pgx_lcd_9340_WR_Command_8( 0x3C ); WR MEM CONTINUE

		for( i = 0; i < 320; i++ ) {
			for( j = 0; j < 240; j++ ) {
				//pgx_lcd_9340_WR_Data_8( color );
				//pgx_lcd_9340_WR_Data_16INT( color );
			}
		}
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_test_single_color( int color ) {
		//
		int i , j;
		pgx_lcd_9340_address_set( 0 , 239 , 0 , 319 );
		for( i = 0; i < 320; i++ ) {
			for( j = 0; j < 240; j++ ) {
				//pgx_lcd_9340_WR_Data_8( color );
				pgx_lcd_9340_WR_data_16INT( color );
			}
		}
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_test_single_gradient( int color ) {    //da rivedere
		//
		int i , j;
		pgx_lcd_9340_address_set( 0 , 239 , 0 , 319 );       //??
		for( i = 0; i < 320; i++ ) {
			for( j = 0; j < 240; j++ ) {
				//pgx_lcd_9340_WR_Data_8( color );
				pgx_lcd_9340_WR_data_16INT( color );
			}
			color = color + 32;
		}
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_address_set( unsigned int x1 , unsigned int x2 , unsigned int y1 , unsigned int y2 ) {
		//
		pgx_lcd_9340_WR_command_8( 0x2a );
		pgx_lcd_9340_WR_data_16INT( x1 );
		pgx_lcd_9340_WR_data_16INT( x2 );
		pgx_lcd_9340_WR_command_8( 0x2b );
		pgx_lcd_9340_WR_data_16INT( y1 );
		pgx_lcd_9340_WR_data_16INT( y2 );
		pgx_lcd_9340_WR_command_8( 0x2c );
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_set_pos( unsigned int x , unsigned int y ) {                    //VERIFICARE!
		//
		pgx_lcd_9340_WR_command_8( 0x2a );
		pgx_lcd_9340_WR_data_16( x >> 8 , x );
		pgx_lcd_9340_WR_command_8( 0x2b );
		pgx_lcd_9340_WR_data_16( y >> 8 , y );
		pgx_lcd_9340_WR_command_8( 0x2c );
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_set_pos_2( unsigned int x0 , unsigned int y0 , unsigned int x1 , unsigned int y1 ) {              //VERIFICARE!
		//
		pgx_lcd_9340_WR_command_8( 0x2A );
		pgx_lcd_9340_WR_data_8( x0 >> 8 );
		pgx_lcd_9340_WR_data_8( x0 );
		pgx_lcd_9340_WR_data_8( x1 >> 8 );
		pgx_lcd_9340_WR_data_8( x1 );

		pgx_lcd_9340_WR_command_8( 0x2B );
		pgx_lcd_9340_WR_data_8( y0 >> 8 );
		pgx_lcd_9340_WR_data_8( y0 );
		pgx_lcd_9340_WR_data_8( y1 >> 8 );
		pgx_lcd_9340_WR_data_8( y1 );
		pgx_lcd_9340_WR_command_8( 0x2c );
	}

	//----------------------------------------------------------------------------


	void  pgx_lcd_9340_ram_adress_set( void ) {
		//
		pgx_lcd_9340_WR_command_8( 0x2A );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0xaf );

		pgx_lcd_9340_WR_command_8( 0x2B );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0x00 );
		pgx_lcd_9340_WR_data_8( 0xdb );
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_test_picture( unsigned char *map ) {
		//
		int i , j;
		pgx_lcd_9340_ram_adress_set( );
		for( i = 0; i < 76; i++ ) {
			for( j = 0; j < 96; j++ ) {
				pgx_lcd_9340_WR_data_16( map[ 192 * i + j * 2 ] , map[ 192 * i + j * 2 + 1 ] );
			}
		}
	}

	//----------------------------------------------------------------------------


	void pgx_lcd_9340_show_image( const unsigned char *image ) {
		//
		int i , j , k;
		unsigned char picH , picL;
		pgx_lcd_9340_disp_single_color( 0xff , 0xff );
		for( k = 0; k < 8; k++ ) {
			for( j = 0; j < 6; j++ ) {
				pgx_lcd_9340_set_pos_2( 40 * j , 40 * k , 40 * j + 39 , 40 * k + 39 );
				for( i = 0; i < 1600; i++ ) {
					picH = *( image + i * 2 + 1 );
					picL = *( image + i * 2 );
					pgx_lcd_9340_WR_data_16( picH , picL );
				}
			}
		}
	}
#endif


