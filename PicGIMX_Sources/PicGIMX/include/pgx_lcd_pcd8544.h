//
// pgx_lcd_pcd8544.h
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

/*!		\file			pgx_lcd_pcd8544.h
		\version		0.5-0
		\date			2002 - 2014
		\brief			
		\details		
		\author			Danilo Zannoni (AsYntote)
		\author			Corrado Tumiati (SkyMatrix)
		\copyright		Released under the terms of the GNU General Public License v2<BR>
						[ http://gkript.org/gk_gpl_v2.php ]
*/

#ifndef _PGIMX_LCD_PCD8544_H_
	#define _PGIMX_LCD_PCD8544_H_
	
	#if	( PGIMX_LCD_PCD8544 == PGX_ENABLE )
		
		#define	PGX_PCD8544_DATA							1
		#define	PGX_PCD8544_COMMAND						0
		
		#define	PGX_PCD8544_CONFIGURATION				0x08
		#define	PGX_PCD8544_FUNCTION						0x20
		#define	PGX_PCD8544_ADDRESS_Y					0x40
		#define	PGX_PCD8544_ADDRESS_X					0x80
		#define	PGX_PCD8544_EXT_TEMP_CONTROL				0x04
		#define	PGX_PCD8544_EXT_BIAS_CONTROL				0x10
		#define	PGX_PCD8544_EXT_SET_VOP					0x80

		void 	pgx_lcd_pcd8544_reset					( void );
		void	pgx_lcd_pcd8544_init						( void );
		void	pgx_lcd_pcd8544_send						( _pgx_Uint8 dc , _pgx_Uint8 chr );
		void	pgx_lcd_pcd8544_clear					( _pgx_Uint8 wb );			//white = 0; black = 1

		void	pgx_lcd_pcd8544_backlight				( _pgx_int8 flag );
		void	pgx_lcd_pcd8544_set_pos					( _pgx_Uint8 x , _pgx_Uint8 y );
		
		#if ( PGIMX_FONT == PGX_ENABLE )
			void	pgx_lcd_pcd8544_send_char			( _pgx_Uint8 character );
			void    pgx_lcd_pcd8544_font_select			( rom const _pgx_Uint8 * font );
			void	pgx_lcd_pcd8544_send_string_rom		( rom _pgx_int8* string );
			void	pgx_lcd_pcd8544_send_string			( _pgx_int8 * string );
		#endif
		
		#if defined( PGX_LCD_PCD8544_VMEM_AMOUNT ) 
			#undef	PGX_LCD_PCD8544_VMEM_AMOUNT
		#endif
		
		#define PGX_LCD_PCD8544_VMEM_AMOUNT		504
		
		#if ( ( 2 * PGX_MAX_RAM ) > ( 5 * PGX_LCD_PCD8544_VMEM_AMOUNT ) )		// PGX_MAX_RAM > 2.5 * VMEM, in integers (XC8 preprocessor)
			#if	( PGX_LCD_PCD8544_VIDEO_MEMORY == PGX_YES )
				_pgx_Ubuffer vbuff_pcd8544[ PGX_LCD_PCD8544_VMEM_AMOUNT ];
				#if defined( _GIM_H_ )
					#if ( PGX_VERBOSE == PGX_ENABLE )
						#warning	PGX_HS_PG PGX_HM_LCD_PCD8544 This amount of allocated RAM ( 504 Bytes ) may cause errors during linking. Use the correct file LKR equipped by PicGIMX relating to the selected MCU.
					#endif
				#endif
			#else
				#if defined( _GIM_H_ )
					#if ( PGX_VERBOSE == PGX_ENABLE ) && ( PGX_SUGGESTION == PGX_ENABLE )
						#warning	PGX_HS_PG PGX_HM_LCD_PCD8544 PGX_HS_SUGG This MCU can use the VIDEO BUFFER. Keep on mind.
					#endif
				#endif
			#endif
		#else
			#if defined( _GIM_H_ )
				#if ( PGX_VERBOSE == PGX_ENABLE )
					#warning	PGX_HS_PG PGX_HM_LCD_PCD8544 Not enough RAM ( PGX_MAX_RAM Bytes ) to use VIDEO BUFFER
				#endif
			#endif
		#endif
	#endif
#endif /* _PGIMX_LCD_PCD8544_H_ */

/*!	\page 		PGIMX_LCD_PCD8544			LCD PCD8544 module


*/


