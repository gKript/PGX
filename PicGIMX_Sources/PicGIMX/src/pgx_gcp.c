/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_gcp.c
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (AsYntote) - Corrado Tumiati (SkyMatrix)

	Current Milestone :		0.6
	Current version :		0.6-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_caldelay.h

	START LICENSE	GPL	V3.0

		PicGIMX is a "modular library from scratch".
		PicGIMX is developed to work with PIC18F (R) MCU family only.

		Copyright (C) 2015  gKript.org - We.PIC project - <http://www.gkript.org>

		This program is free software: you can redistribute it and/or modify
		it under the terms of the GNU General Public License as published by
		the Free Software Foundation, either version 3 of the License, or
		(at your option) any later version.

		This program is distributed in the hope that it will be useful,
		but WITHOUT ANY WARRANTY; without even the implied warranty of
		MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
		GNU General Public License for more details.

		You should have received a copy of the GNU General Public License
		along with this program.  If not, see <http://www.gnu.org/licenses/>.

	END LICENSE
 */

 /*!
		\file		pgx_gcp.c
		\version	0.6-0
		\date		2002 - 2017
		\brief		GCP - General Communication Protocol
		\author		Danilo Zannoni (AsYntote)
		\author		Corrado Tumiati (SkyMatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a file defined as public and therefore would not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

//GCP - General Communication Protocol
//--------------------------------------------------------------------------
//All byte are binary, otherwise specified.
//Communication is always 1 byte at time.
//Check linker for memory allocation sizeof(config struct x # struct).
//Call gcp_Init() one time before use!
//controllare che nessun valore degli errori sia il ':' PGX_GCP_CONTROL_ESCAPE
//
//Buffer-RX(A) = Buffer-TX(B) &&
//Buffer-RX(B) = Buffer-TX(A)
//
//--------------------------------------------------------------------------
//	Step order:
//	- Engage (Controlla la versione (opzioonale) e poi impegna la linea. Crea collegamento. Determina il verso: chi lo esegue trasmette dei dati. Tutti i comandi seguenti sono accettati previo questo.)
//	- Version (Verifica della versione (optzionale) sia use app che PicGIMX version.
//	- Config (Modifica il tipo di dato. Default #1 byte alla volta. Opzionale. Puo' essere eseguito dentro e fuori la tx data, ma dentro engage.)
//	- Data (Modalita' di trasferimento dei dati. Tra un dato e l'altro, puo' essere eseguito il config.)
//	- <send data> e/o Config. Si puo' anche escire dal modo Data e rientrare, cambiare configurazione dentro e fuori e tx dati in modo asincrono.
//	- Request (La esegue chi riceve per poter trasmettere invertendo i ruoli rispettando l'engage)
//	- Data_End (Solo dopo comando data. Per uscira dalla modalita' Data)
//	- Status (Verifica quanti byte sono giunti a destinazione. Se il buffer e' pieno setta un flag nella configurazione. Eseguibile solo fuori dal modo data.)
//	- Mod_Status (Forza il cambio dello stato del valore di stato del buzzer; utile in caso di stringhe che possono limitare la trasmissime alla loro lunghezza e non a quella di tutto il buffer, impostando manualmente lo status a full.
//	- Crc (Esegue crc del buffer locale, lo trasmette a remoto che lo confronta e ritorna esito. Eseguibile solo fuori dal modo data.)
//	- Engage_End (Libera la linea. Chiude collegamento. Permette all corrispondente di eseguire l'engage per trasmettere a sua volta.)
//	- Reset (Reinizializza solo in locale; eseguibile in qualunque momento)
//	- Reset-Local (Reinizializza prima a remoto e poi in locale; eseguibile in qualunque momento)
//	- Streaming (Blocca la rx() fino a che riceve e ritorna direttamente un byte)
//	Usage:	Execute gcp_Init(), Engage(), Config(), Data()... tx data... Data_End(), Engage_End()...
//--------------------------------------------------------------------------

//considerare di clear_buffer quando non c'e' risposta che si accumulano nel buffer

#include "pgx.h"

#if ( PGIMX_GCP == PGX_ENABLE )

	#if	( PGX_PROJECT_STATE == PGX_DEBUG )
		#warning	PicGIMX >>> Message >>> This file is compiling.
	#endif
	
	//---[ Global Statements ]-------------------------------------------------
	
	//---[ Rx varuable ]---
	_pgx_Uint8	pgx_gcp_dbyte;							//rx byte
	
	//---[ Buffer variable ]---
	_pgx_Uint8	pgx_gcp_nconfig;							//config id number
	_pgx_Uint16	pgx_gcp_bindex;							//variabile di supporto alla modifica dell'indice del buffer
	
	//---[ Index ]---
	_pgx_Uint8 	pgx_gcp_rdr_index;						//non parte sempre da zero e permette la scansione continua di tutti i buffer
	_pgx_Uint8 	pgx_gcp_rdu_index;						//non parte sempre da zero e permette la scansione continua di tutti i buffer
	_pgx_Uint8 	pgx_gcp_rde_index;						//non parte sempre da zero e permette la scansione continua di tutti i buffer
	
	//---[ Flag ]---
	_pgx_Uint8	pgx_gcp_flag_tx;							//(no 1 bit flag, too slow )	E' il master, chi invia control.
	_pgx_Uint8	pgx_gcp_flag_engage;						//(no 1 bit flag, too slow)
	_pgx_Uint8	pgx_gcp_flag_data_mode;					//(no 1 bit flag, too slow)
	_pgx_Uint8	pgx_gcp_flag_request;					//(no 1 bit flag, too slow)
	_pgx_Uint8	pgx_gcp_flag_streaming;					//(no 1 bit flag, too slow)
	
 	//---[ Crc variable ]---
	#if ( PGX_GCP_CRC_ENABLE == PGX_ENABLE )
		_pgx_Uint32_VAL	pgx_gcp_crc32_local;				//variabile di supporto al calcolo e contenimento della crc del buffer
		_pgx_Uint32_VAL	pgx_gcp_crc32_remote;			//variabile di supporto al calcolo e contenimento della crc del buffer
	#endif

	//---[ Application name helpers (C18 strcpypgm2ram / strcmppgm2ram replacement) ]---
	//	The name is PGX_GCP_APPLICATION_NAME: exactly 4 characters, no terminator stored in the structure.
	static void pgx_gcp_app_name_copy( _pgx_Uint8 * dst , const char * src ) {
		_pgx_Uint8	i;
		for( i = 0 ; i < 4 ; i++ )
			dst[ i ] = (_pgx_Uint8)src[ i ];
	}
	static _pgx_Uint8 pgx_gcp_app_name_equal( const _pgx_Uint8 * a , const char * b ) {
		_pgx_Uint8	i;
		for( i = 0 ; i < 4 ; i++ )
			if( a[ i ] != (_pgx_Uint8)b[ i ] )
				return PGX_NO;
		return PGX_YES;
	}

	//---[ Struct ]---
	struct	pgx_gcp_str_version	pgx_gcp_version;
	struct	pgx_gcp_str_config 	pgx_gcp_v_config[ PGX_GCP_CONFIGS_NUMBER + 1 ];	//Configuration types structures vector
	struct	pgx_gcp_str_udata	pgx_gcp_udata;
	
	//---[ Default Buffer ]---
	_pgx_Uint8	pgx_gcp_buffer_rx_default[ PGX_GCP_BUFFER_RX_DEFAULT_LENGTH ];	//rx user buffer (config 00) - DEFAULT
	
	//---[ User Buffer ]---
	#if ( PGX_GCP_BUFFER_RX_01_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_01[ PGX_GCP_BUFFER_RX_01_LENGTH ];			//rx user buffer (config 01)
	#endif
	#if ( PGX_GCP_BUFFER_RX_02_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_02[ PGX_GCP_BUFFER_RX_02_LENGTH ];			//rx user buffer (config 02)
	#endif
	#if ( PGX_GCP_BUFFER_RX_03_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_03[ PGX_GCP_BUFFER_RX_03_LENGTH ];			//rx user buffer (config 03)
	#endif
	#if ( PGX_GCP_BUFFER_RX_04_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_04[ PGX_GCP_BUFFER_RX_04_LENGTH ];			//rx user buffer (config 04)
	#endif
	#if ( PGX_GCP_BUFFER_RX_05_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_05[ PGX_GCP_BUFFER_RX_05_LENGTH ];			//rx user buffer (config 05)
	#endif
	#if ( PGX_GCP_BUFFER_RX_06_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_06[ PGX_GCP_BUFFER_RX_06_LENGTH ];			//rx user buffer (config 06)
	#endif
	#if ( PGX_GCP_BUFFER_RX_07_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_07[ PGX_GCP_BUFFER_RX_07_LENGTH ];			//rx user buffer (config 07)
	#endif
	#if ( PGX_GCP_BUFFER_RX_08_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_08[ PGX_GCP_BUFFER_RX_08_LENGTH ];			//rx user buffer (config 08)
	#endif
	#if ( PGX_GCP_BUFFER_RX_09_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_09[ PGX_GCP_BUFFER_RX_09_LENGTH ];			//rx user buffer (config 09)
	#endif
	#if ( PGX_GCP_BUFFER_RX_10_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_10[ PGX_GCP_BUFFER_RX_10_LENGTH ];			//rx user buffer (config 10)
	#endif
	#if ( PGX_GCP_BUFFER_RX_11_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_11[ PGX_GCP_BUFFER_RX_11_LENGTH ];			//rx user buffer (config 11)
	#endif
	#if ( PGX_GCP_BUFFER_RX_12_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_12[ PGX_GCP_BUFFER_RX_12_LENGTH ];			//rx user buffer (config 12)
	#endif
	#if ( PGX_GCP_BUFFER_RX_13_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_13[ PGX_GCP_BUFFER_RX_13_LENGTH ];			//rx user buffer (config 13)
	#endif
	#if ( PGX_GCP_BUFFER_RX_14_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_14[ PGX_GCP_BUFFER_RX_14_LENGTH ];			//rx user buffer (config 14)
	#endif
	#if ( PGX_GCP_BUFFER_RX_15_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_15[ PGX_GCP_BUFFER_RX_15_LENGTH ];			//rx user buffer (config 15)
	#endif
	#if ( PGX_GCP_BUFFER_RX_16_ENABLE == PGX_ENABLE )
		_pgx_Uint8	pgx_gcp_buffer_rx_16[ PGX_GCP_BUFFER_RX_16_LENGTH ];			//rx user buffer (config 16)
	#endif
	
	//---[ Function ]--------------------------------------------------------
	
	//---[ Clear Serial Buffer ]---
	void	pgx_gcp_empty_serial( void ) {
		//--------------------------------------------------------------------------
		while( DataRdyUSART() ) { //DataRdyUSART() ret 1 if data is present.
			ReadUSART();
		}
	}
	
	//#######################################################################
	//		I N I T
	//#######################################################################
	void pgx_gcp_init( void ) {		
		//--------------------------------------------------------------------------
		pgx_gcp_reset_local();
		
		//---[ Init HW ]---
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_ENGAGE_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_ENGAGE_LAT = PGX_OFF;
			PGX_GCP_LED_ENGAGE_TRIS = PGX_OUT;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_DATA_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_DATA_LAT = PGX_OFF;
			PGX_GCP_LED_DATA_TRIS = PGX_OUT;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CONFIG_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_CONFIG_LAT = PGX_OFF;
			PGX_GCP_LED_CONFIG_TRIS = PGX_OUT;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CRC_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_CRC_LAT = PGX_OFF;
			PGX_GCP_LED_CRC_TRIS = PGX_OUT;
		#endif		
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_RESET_LAT = PGX_OFF;
			PGX_GCP_LED_RESET_TRIS = PGX_OUT;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_COMMAND_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_COMMAND_LAT = PGX_OFF;
			PGX_GCP_LED_COMMAND_TRIS = PGX_OUT;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_STREAMING_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_STREAMING_LAT = PGX_OFF;
			PGX_GCP_LED_STREAMING_TRIS = PGX_OUT;
		#endif		
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_TX_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_TX_LAT = PGX_OFF;
			PGX_GCP_LED_TX_TRIS = PGX_OUT;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RX_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_RX_LAT = PGX_OFF;
			PGX_GCP_LED_RX_TRIS = PGX_OUT;
		#endif
		
		//---[ Led Test Scan ]---
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_ENGAGE_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_SCAN_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_ENGAGE_LAT = PGX_ON;
			pgx_delay_msec( 200 );
			PGX_GCP_LED_ENGAGE_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_DATA_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_SCAN_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_DATA_LAT = PGX_ON;
			pgx_delay_msec( 200 );
			PGX_GCP_LED_DATA_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CONFIG_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_SCAN_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_CONFIG_LAT = PGX_ON;
			pgx_delay_msec( 200 );
			PGX_GCP_LED_CONFIG_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CRC_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_SCAN_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_CRC_LAT = PGX_ON;
			pgx_delay_msec( 200 );
			PGX_GCP_LED_CRC_LAT = PGX_OFF;
		#endif		
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_SCAN_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_RESET_LAT = PGX_ON;
			pgx_delay_msec( 200 );
			PGX_GCP_LED_RESET_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_COMMAND_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_SCAN_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_COMMAND_LAT = PGX_ON;
			pgx_delay_msec( 200 );
			PGX_GCP_LED_COMMAND_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_STREAMING_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_SCAN_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_STREAMING_LAT = PGX_ON;
			pgx_delay_msec( 200 );
			PGX_GCP_LED_STREAMING_LAT = PGX_OFF;
		#endif	
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_TX_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_SCAN_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_TX_LAT = PGX_ON;
			pgx_delay_msec( 200 );
			PGX_GCP_LED_TX_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RX_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_SCAN_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_RX_LAT = PGX_ON;
			pgx_delay_msec( 200 );
			PGX_GCP_LED_RX_LAT = PGX_OFF;
		#endif
	}
	
	//#######################################################################
	//		R E S E T
	//#######################################################################
	//---[ TX - Reset Control ]---
 	_pgx_Uint8 pgx_gcp_reset( void ) {	//Reset ( remote and local )
		//--------------------------------------------------------------------------
		if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_RESET ) == PGX_OK ) {
			#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) )
				PGX_GCP_LED_RESET_LAT = PGX_ON;
			#endif
			//
			pgx_delay_msec( PGX_GCP_DELAY_RESET_TX );
			Reset();
//			pgx_gcp_reset_local();
//			#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) )
//				PGX_GCP_LED_RESET_LAT = PGX_OFF;
//			#endif
//			#if PGX_ERROR_IS_ENABLE
//				pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
//			#endif
//			return( PGX_OK );
//		}
//		else {
//			#if PGX_ERROR_IS_ENABLE
//				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RESET_FAILED , PGX_ERROR_CRITICAL );
//			#endif
			return( PGX_NOK );
		}
		return( PGX_NOK );		//tx of the reset control byte failed (before the XC8 port: no value)
	}

	//---[ RX - Reset Control ]---
	_pgx_Uint8 pgx_gcp_rx_reset( void ) {
		//--------------------------------------------------------------------------
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_RESET_REPLY );
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_RESET_LAT = PGX_ON;
		#endif
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_RESET_REPLY == PGX_ENABLE ) )
		#endif
		//
		pgx_delay_msec( PGX_GCP_DELAY_RESET_RX );
		Reset();
//		pgx_gcp_reset_local();
//		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) )
//			PGX_GCP_LED_RESET_LAT = PGX_OFF;
//		#endif
//		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_RESET_CLEAR_LCD == PGX_ENABLE ) )
//			pgx_lcd_hd44780_clear( 0 );
//		#endif
//		#if PGX_ERROR_IS_ENABLE
//			pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
//		#endif
		//return( PGX_GCP_OK_RESET_DONE );
		return( PGX_OK );
	}
	
/*
	//---[ TX - Reset Control ]---
	_pgx_Uint8 pgx_gcp_reset( void ) {	//Reset ( remote and local )
		//--------------------------------------------------------------------------
		while( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_RESET ) == PGX_OK ) {
			#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) )
				PGX_GCP_LED_RESET_LAT = PGX_ON;
			#endif
			//
			pgx_delay_msec( PGX_GCP_DELAY_RESET_TX );
			pgx_gcp_reset_local();
			#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) )
				PGX_GCP_LED_RESET_LAT = PGX_OFF;
			#endif
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
		#endif
		return( PGX_OK );
	}
	
	//---[ RX - Reset ]---
	_pgx_Uint8 pgx_gcp_rx_reset( void ) {
		//--------------------------------------------------------------------------
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_RESET_REPLY );
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_RESET_LAT = PGX_ON;
		#endif
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_RESET_REPLY == PGX_ENABLE ) )
		#endif
		//
		pgx_delay_msec( PGX_GCP_DELAY_RESET_RX );	//to show led
		pgx_gcp_reset_local();
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_RESET_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_RESET_CLEAR_LCD == PGX_ENABLE ) )
		#endif
 		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
		#endif
		//return( PGX_GCP_OK_RESET_DONE );
		return( PGX_OK ); 
	}
*/	
	//---[ Reset Local ]---
	void pgx_gcp_reset_local( void ) {	//Reset ( local only )
		//--------------------------------------------------------------------------
		//---[ Variables Initialization ]---
		pgx_gcp_nconfig				= 0;
		pgx_gcp_flag_tx				= PGX_NO;
		pgx_gcp_flag_engage			= PGX_NO;
		//pgx_gcp_flag_version		= PGX_NO;
		pgx_gcp_flag_data_mode		= PGX_NO;
		pgx_gcp_flag_request			= PGX_NO;
		pgx_gcp_flag_streaming		= PGX_NO;
		pgx_gcp_bindex				= 0;
		pgx_gcp_rdr_index			= 0;
		pgx_gcp_rdu_index			= 0;
		pgx_gcp_rde_index			= 0;
		//pgx_gcp_dbyte				= 0;		//!< Doesn't need.>
		//pgx_gcp_crc32_local		= 0;		//!< Doesn't need.>
		//pgx_gcp_crc32_remote		= 0;		//!< Doesn't need.>
		
		//---[ Clear Serial Buffer ]---
		pgx_gcp_empty_serial();
		
		//---[ Clear Led ]---
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_ENGAGE_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_ENGAGE_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_DATA_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_DATA_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CONFIG_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_CONFIG_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CRC_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_CRC_LAT = PGX_OFF;
		#endif		
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RESET_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_RESET_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_COMMAND_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_COMMAND_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_STREAMING_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_STREAMING_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_TX_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_TX_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RX_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_RX_LAT = PGX_OFF;
		#endif
		
		//---[ Clear Lcd ]---
		#if ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) 
		#endif
		
		//---[ Version Struct Initialization ]---
		pgx_gcp_app_name_copy( pgx_gcp_version.user_app_name , PGX_GCP_APPLICATION_NAME );
		pgx_gcp_version.user_app_version_major	= PGX_GCP_APPLICATION_VERSION_MAJOR;
		pgx_gcp_version.user_app_version_minor	= PGX_GCP_APPLICATION_VERSION_MINOR;
		pgx_gcp_version.pgx_version_major		= PGX_MAJOR;
		pgx_gcp_version.pgx_version_minor		= PGX_MINOR;

		//---[ Config Struct Initialization ]---
		//---[ Config Buffer 00 - Default ]---
		pgx_gcp_v_config[ 0 ].xbuffer_ptr 	= pgx_gcp_buffer_rx_default;
		pgx_gcp_v_config[ 0 ].xbuffer_length = PGX_GCP_BUFFER_RX_DEFAULT_LENGTH;
		pgx_gcp_v_config[ 0 ].xbuffer_index	= 0;
		
		#if ( PGX_GCP_BUFFER_RX_01_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 01 ]---
			pgx_gcp_v_config[ 1 ].xbuffer_ptr			= pgx_gcp_buffer_rx_01;
			pgx_gcp_v_config[ 1 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_01_MODE;
			pgx_gcp_v_config[ 1 ].xbuffer_length			= PGX_GCP_BUFFER_RX_01_LENGTH;
			pgx_gcp_v_config[ 1 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 1 ].xbuffer_status		= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_02_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 02 ]---
			pgx_gcp_v_config[ 2 ].xbuffer_ptr			= pgx_gcp_buffer_rx_02;
			pgx_gcp_v_config[ 2 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_02_MODE;
			pgx_gcp_v_config[ 2 ].xbuffer_length			= PGX_GCP_BUFFER_RX_02_LENGTH;
			pgx_gcp_v_config[ 2 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 2 ].xbuffer_status		= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_03_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 03 ]---
			pgx_gcp_v_config[ 3 ].xbuffer_ptr			= pgx_gcp_buffer_rx_03;
			pgx_gcp_v_config[ 3 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_03_MODE;
			pgx_gcp_v_config[ 3 ].xbuffer_length			= PGX_GCP_BUFFER_RX_03_LENGTH;
			pgx_gcp_v_config[ 3 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 3 ].xbuffer_status		= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif	
		#if ( PGX_GCP_BUFFER_RX_04_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 04 ]---
			pgx_gcp_v_config[ 4 ].xbuffer_ptr			= pgx_gcp_buffer_rx_04;
			pgx_gcp_v_config[ 4 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_04_MODE;
			pgx_gcp_v_config[ 4 ].xbuffer_length			= PGX_GCP_BUFFER_RX_04_LENGTH;
			pgx_gcp_v_config[ 4 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 4 ].xbuffer_status		= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_05_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 05 ]---
			pgx_gcp_v_config[ 5 ].xbuffer_ptr			= pgx_gcp_buffer_rx_05;
			pgx_gcp_v_config[ 5 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_05_MODE;
			pgx_gcp_v_config[ 5 ].xbuffer_length			= PGX_GCP_BUFFER_RX_05_LENGTH;
			pgx_gcp_v_config[ 5 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 5 ].xbuffer_status		= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_06_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 06 ]---
			pgx_gcp_v_config[ 6 ].xbuffer_ptr			= pgx_gcp_buffer_rx_06;
			pgx_gcp_v_config[ 6 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_06_MODE;
			pgx_gcp_v_config[ 6 ].xbuffer_length			= PGX_GCP_BUFFER_RX_06_LENGTH;
			pgx_gcp_v_config[ 6 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 6 ].xbuffer_status		= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_07_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 07 ]---
			pgx_gcp_v_config[ 7 ].xbuffer_ptr			= pgx_gcp_buffer_rx_07;
			pgx_gcp_v_config[ 7 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_07_MODE;
			pgx_gcp_v_config[ 7 ].xbuffer_length			= PGX_GCP_BUFFER_RX_07_LENGTH;
			pgx_gcp_v_config[ 7 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 7 ].xbuffer_status		= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_08_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 08 ]---
			pgx_gcp_v_config[ 8 ].xbuffer_ptr			= pgx_gcp_buffer_rx_08;
			pgx_gcp_v_config[ 8 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_08_MODE;
			pgx_gcp_v_config[ 8 ].xbuffer_length			= PGX_GCP_BUFFER_RX_08_LENGTH;
			pgx_gcp_v_config[ 8 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 8 ].xbuffer_status		= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_09_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 09 ]---
			pgx_gcp_v_config[ 9 ].xbuffer_ptr			= pgx_gcp_buffer_rx_09;
			pgx_gcp_v_config[ 9 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_09_MODE;
			pgx_gcp_v_config[ 9 ].xbuffer_length			= PGX_GCP_BUFFER_RX_09_LENGTH;
			pgx_gcp_v_config[ 9 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 9 ].xbuffer_status		= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_10_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 10 ]---
			pgx_gcp_v_config[ 10 ].xbuffer_ptr			= pgx_gcp_buffer_rx_10;
			pgx_gcp_v_config[ 10 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_10_MODE;
			pgx_gcp_v_config[ 10 ].xbuffer_length		= PGX_GCP_BUFFER_RX_10_LENGTH;
			pgx_gcp_v_config[ 10 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 10 ].xbuffer_status	= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_11_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 011 ]---
			pgx_gcp_v_config[ 11 ].xbuffer_ptr			= pgx_gcp_buffer_rx_11;
			pgx_gcp_v_config[ 11 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_11_MODE;
			pgx_gcp_v_config[ 11 ].xbuffer_length		= PGX_GCP_BUFFER_RX_11_LENGTH;
			pgx_gcp_v_config[ 11 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 11 ].xbuffer_status	= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_12_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 012 ]---
			pgx_gcp_v_config[ 12 ].xbuffer_ptr			= pgx_gcp_buffer_rx_12;
			pgx_gcp_v_config[ 12 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_12_MODE;
			pgx_gcp_v_config[ 12 ].xbuffer_length		= PGX_GCP_BUFFER_RX_12_LENGTH;
			pgx_gcp_v_config[ 12 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 12 ].xbuffer_status	= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_13_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 013 ]---
			pgx_gcp_v_config[ 13 ].xbuffer_ptr			= pgx_gcp_buffer_rx_13;
			pgx_gcp_v_config[ 13 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_13_MODE;
			pgx_gcp_v_config[ 13 ].xbuffer_length		= PGX_GCP_BUFFER_RX_13_LENGTH;
			pgx_gcp_v_config[ 13 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 13 ].xbuffer_status	= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_14_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 14 ]---
			pgx_gcp_v_config[ 14 ].xbuffer_ptr			= pgx_gcp_buffer_rx_14;
			pgx_gcp_v_config[ 14 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_14_MODE;
			pgx_gcp_v_config[ 14 ].xbuffer_length		= PGX_GCP_BUFFER_RX_14_LENGTH;
			pgx_gcp_v_config[ 14 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 14 ].xbuffer_status	= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_15_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 15 ]---
			pgx_gcp_v_config[ 15 ].xbuffer_ptr			= pgx_gcp_buffer_rx_15;
			pgx_gcp_v_config[ 15 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_15_MODE;
			pgx_gcp_v_config[ 15 ].xbuffer_length		= PGX_GCP_BUFFER_RX_15_LENGTH;
			pgx_gcp_v_config[ 15 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 15 ].xbuffer_status	= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif
		#if ( PGX_GCP_BUFFER_RX_16_ENABLE == PGX_ENABLE )
			//---[ Config Buffer 16 ]---
			pgx_gcp_v_config[ 16 ].xbuffer_ptr			= pgx_gcp_buffer_rx_16;
			pgx_gcp_v_config[ 16 ].xbuffer_mode			= PGX_GCP_BUFFER_RX_16_MODE;
			pgx_gcp_v_config[ 16 ].xbuffer_length		= PGX_GCP_BUFFER_RX_16_LENGTH;
			pgx_gcp_v_config[ 16 ].xbuffer_index			= 0;
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				pgx_gcp_v_config[ 16 ].xbuffer_status	= PGX_GCP_BUFFER_EMPTY;
			#endif
		#endif		
	}
	
	//#######################################################################
	//		V E R S I O N   -   C H E C K
	//#######################################################################
	//---[ TX - Version Check ]---
	_pgx_Uint8 pgx_gcp_tx_version( void ) {	
		//--------------------------------------------------------------------------
		//	Called by Engage, NOT directly.
		//--------------------------------------------------------------------------
		if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_VERSION ) == PGX_OK ) {
			pgx_gcp_send_byte_serial( pgx_gcp_version.user_app_name[ 0 ] );
			pgx_gcp_send_byte_serial( pgx_gcp_version.user_app_name[ 1 ] );
			pgx_gcp_send_byte_serial( pgx_gcp_version.user_app_name[ 2 ] );
			pgx_gcp_send_byte_serial( pgx_gcp_version.user_app_name[ 3 ] );
			pgx_gcp_send_byte_serial( pgx_gcp_version.user_app_version_major );
			pgx_gcp_send_byte_serial( pgx_gcp_version.user_app_version_minor );
			pgx_gcp_send_byte_serial( pgx_gcp_version.pgx_version_major );
			pgx_gcp_send_byte_serial( pgx_gcp_version.pgx_version_minor );
			//
			if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
				if( pgx_gcp_dbyte == PGX_OK )
					//pgx_gcp_flag_version = PGX_YES;
					#if ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE )
					#endif
					return( PGX_OK );
			}
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_VERSION_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//---[ RX - Version Check ]---
	_pgx_Uint8 pgx_gcp_rx_version( void ) {
		//--------------------------------------------------------------------------
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_ENGAGE_REPLY == PGX_ENABLE ) )
		#endif
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_VERSION_REPLY );
		//---[ Version Check ]---
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK )
			pgx_gcp_version.user_app_name[ 0 ] = pgx_gcp_dbyte;
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK )
			pgx_gcp_version.user_app_name[ 1 ] = pgx_gcp_dbyte;
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK )
			pgx_gcp_version.user_app_name[ 2 ] = pgx_gcp_dbyte;
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK )
			pgx_gcp_version.user_app_name[ 3 ] = pgx_gcp_dbyte;
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK )
			pgx_gcp_version.user_app_version_major = pgx_gcp_dbyte;
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK )
			pgx_gcp_version.user_app_version_minor = pgx_gcp_dbyte;
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK )
			pgx_gcp_version.pgx_version_major = pgx_gcp_dbyte;
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK )
			pgx_gcp_version.pgx_version_minor = pgx_gcp_dbyte;
		
		if( pgx_gcp_app_name_equal( pgx_gcp_version.user_app_name, PGX_GCP_APPLICATION_NAME ) ) {		//signed char strcmppgm2ram( const char * str1, const rom char * str2 ) return 0 if matched.
			if( pgx_gcp_version.user_app_version_major == PGX_GCP_APPLICATION_VERSION_MAJOR ) {
				if( pgx_gcp_version.user_app_version_minor == PGX_GCP_APPLICATION_VERSION_MINOR ) {
					if( pgx_gcp_version.pgx_version_major == PGX_MAJOR ) {
						if( pgx_gcp_version.pgx_version_minor == PGX_MINOR ) {
							pgx_gcp_send_byte_serial( PGX_OK );
							//pgx_gcp_flag_version = PGX_YES;
							return( PGX_OK );
						}
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_VERSION_WRONG_PICGIM_MINOR , PGX_ERROR_ERROR );
						#endif
						return( PGX_NOK );
					}
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_VERSION_WRONG_PICGIM_MAJOR , PGX_ERROR_ERROR );
					#endif
					return( PGX_NOK );
				}
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_VERSION_WRONG_APPLICATION_MINOR , PGX_ERROR_ERROR );
				#endif
				return( PGX_NOK );
			}
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_VERSION_WRONG_APPLICATION_MAIOR , PGX_ERROR_ERROR );
			#endif
			return( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_VERSION_WRONG_APPLICATION_NAME , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
		//PGX_GCP_ERROR_VERSION_FAILED
	}
		
	//#######################################################################
	//---[   E N G A G E   ]---
	//#######################################################################
	//---[ TX - Engage Control ]---
	_pgx_Uint8 pgx_gcp_engage( void ) {	
		//--------------------------------------------------------------------------
		if( pgx_gcp_flag_engage == PGX_NO ) {
			#if ( PGX_GCP_VERSION_CHECK_ENABLE == PGX_ENABLE )
				if( pgx_gcp_tx_version() != PGX_OK )
					return( PGX_NOK );
			#endif
			if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_ENGAGE ) == PGX_OK ) {
				pgx_gcp_flag_engage = PGX_YES;
				pgx_gcp_flag_tx = PGX_YES;
				#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_ENGAGE_ENABLE == PGX_ENABLE ) )
					PGX_GCP_LED_ENGAGE_LAT = PGX_ON;
				#endif
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
				#endif
				return( PGX_OK );
			}
  			// #if ( PGX_GCP_AUTORESET_ENGAGE_ENABLE == PGX_ENABLE )
				// if( pgx_gcp_reset() == PGX_OK ) {
					// #if PGX_ERROR_IS_ENABLE
						// pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_ENGAGE_RESETTED , PGX_ERROR_WARNING );
					// #endif
					// return( PGX_OK );
				// }
			// #endif
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_ENGAGE_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//---[ RX - Engage ]---
	_pgx_Uint8 pgx_gcp_rx_engage( void ) {
		//--------------------------------------------------------------------------
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_ENGAGE_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_ENGAGE_LAT = PGX_ON;
		#endif
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_ENGAGE_REPLY == PGX_ENABLE ) )
		#endif
		// #if ( PGX_GCP_VERSION_CHECK_ENABLE == PGX_ENABLE )
			// if( pgx_gcp_rx_version() != PGX_YES )
				// return( PGX_NOK );
		// #endif
//		pgx_gcp_empty_serial(); ???qua?
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_ENGAGE_REPLY );
		pgx_gcp_flag_engage = PGX_YES;
		pgx_gcp_flag_tx = PGX_NO;
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
		#endif
		return( PGX_OK );
	}
	
	//#######################################################################
	//		E N G A G E   -   E N D
	//#######################################################################
	//---[ TX - Engage End Control ]---
	_pgx_Uint8 pgx_gcp_engage_end( void ) {	
		//--------------------------------------------------------------------------
		if( ( pgx_gcp_flag_engage == PGX_YES ) && ( pgx_gcp_flag_data_mode == PGX_NO ) ) {
			if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_ENGAGE_END ) == PGX_OK ) {
				pgx_gcp_flag_engage = PGX_NO;
				pgx_gcp_flag_tx = PGX_NO;
				//pgx_gcp_flag_version = PGX_NO;
				#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_ENGAGE_ENABLE == PGX_ENABLE ) )
					PGX_GCP_LED_ENGAGE_LAT = PGX_OFF;
				#endif
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
				#endif
				return( PGX_OK );
			}
		}	
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_ENGAGE_END_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//---[ RX - Engage End Control ]---
	_pgx_Uint8 pgx_gcp_rx_engage_end( void ) {
		//--------------------------------------------------------------------------
		pgx_gcp_flag_engage = PGX_NO;
		pgx_gcp_flag_tx = PGX_NO;
		//pgx_gcp_flag_version = PGX_NO;
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_ENGAGE_END_REPLY == PGX_ENABLE ) )
		#endif
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_ENGAGE_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_ENGAGE_LAT = PGX_OFF;
		#endif
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_ENGAGE_END_REPLY );						//rispondere con ':x' per chiudere la comunicazione; si dovra' reiniziare con 'k'
		//pgx_lcd_hd44780_write_string( 0 , pgx_gcp_v_config[ 1 ].xbuffer_ptr );	//???? //mod //questa funziona, ma se messa nel main, no! bisogna usare indice 0!?!?
		//get = 0;
		return( PGX_OK );
	}
	
	//#######################################################################
	//		D A T A
	//#######################################################################
	//---[ TX - Data Control ]---
	_pgx_Uint8 pgx_gcp_data( void ) {		
		//--------------------------------------------------------------------------
		if( ( pgx_gcp_flag_engage == PGX_YES ) && ( pgx_gcp_flag_data_mode == PGX_NO ) ) {
			if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_DATA ) == PGX_OK ) {
				pgx_gcp_flag_data_mode = PGX_YES;
				#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_DATA_ENABLE == PGX_ENABLE ) )
					PGX_GCP_LED_DATA_LAT = PGX_ON;
				#endif
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
				#endif
				return( PGX_OK );
			}
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_DATA_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//---[ RX - Data Control ]---
	_pgx_Uint8 pgx_gcp_rx_data( void ) {
		//--------------------------------------------------------------------------
		pgx_gcp_flag_data_mode = PGX_YES;
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_DATA_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_DATA_LAT = PGX_ON;
		#endif
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_DATA_REPLY == PGX_ENABLE ) )
		#endif
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_DATA_REPLY );
		return( PGX_OK );
	}
	
	//#######################################################################
	//		D A T A   -   E N D
	//#######################################################################
	//---[ TX - Data End Control ]---
	_pgx_Uint8 pgx_gcp_data_end( void ) { 		
		//--------------------------------------------------------------------------
		if( ( pgx_gcp_flag_engage == PGX_YES ) && ( pgx_gcp_flag_data_mode == PGX_YES ) ) {
			if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_DATA_END ) == PGX_OK ) {
				pgx_gcp_flag_data_mode = PGX_NO;
				#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_DATA_ENABLE == PGX_ENABLE ) )
					PGX_GCP_LED_DATA_LAT = PGX_OFF;
				#endif
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
				#endif
				return( PGX_OK );
			}
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_DATA_END_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//---[ RX - Data End Control ]---
	_pgx_Uint8 pgx_gcp_rx_data_end( void ) {
		//--------------------------------------------------------------------------
		pgx_gcp_flag_data_mode = PGX_NO;
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_DATA_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_DATA_LAT = PGX_OFF;
		#endif
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_DATA_END_REPLY == PGX_ENABLE ) )
		#endif
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_DATA_END_REPLY );
		return( PGX_OK );
	}
	
	//#######################################################################
	//		C O N F I G
	//#######################################################################
	//---[ TX - Config Control ]---
	_pgx_Uint8 pgx_gcp_config( _pgx_Uint8 configuration ) {	
		//--------------------------------------------------------------------------
		if( pgx_gcp_flag_engage == PGX_YES ) {
			if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_CONFIG ) == PGX_OK ) {
				#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CONFIG_ENABLE == PGX_ENABLE ) )
					PGX_GCP_LED_CONFIG_LAT = PGX_ON;
				#endif
				pgx_gcp_send_byte_serial( configuration );
				if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
					if( pgx_gcp_dbyte == configuration ) {
						//pgx_gcp_send_byte_serial( PGX_GCP_CONFIG_OK );
						pgx_gcp_send_byte_serial( PGX_OK );
						pgx_gcp_nconfig = configuration;
						#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CONFIG_NUMBER == PGX_ENABLE ) )
						#endif
						#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CONFIG_ENABLE == PGX_ENABLE ) )
							PGX_GCP_LED_CONFIG_LAT = PGX_OFF;
						#endif
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
						#endif
						return( PGX_OK );
					}
				}
			}
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_CONFIG_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//---[ RX - Config Control ]---
	_pgx_Uint8 pgx_gcp_rx_config( void ) {
		//--------------------------------------------------------------------------
		_pgx_Uint8 temp;
		
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CONFIG_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_CONFIG_LAT = PGX_ON;
		#endif
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CONFIG_REPLY == PGX_ENABLE ) )
		#endif
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_CONFIG_REPLY );
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
			//pgx_gcp_nconfig = pgx_gcp_dbyte;
			temp = pgx_gcp_dbyte;
			//pgx_gcp_send_byte_serial( pgx_gcp_nconfig );
			pgx_gcp_send_byte_serial( temp );
			if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
				//if( pgx_gcp_dbyte == PGX_GCP_CONFIG_OK ) {
				if( pgx_gcp_dbyte == PGX_OK ) {
					pgx_gcp_nconfig = temp;
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CONFIG_NUMBER_REPLY == PGX_ENABLE ) )
					#endif
					#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CONFIG_ENABLE == PGX_ENABLE ) )
						PGX_GCP_LED_CONFIG_LAT = PGX_OFF;
					#endif 
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
					#endif
					//return( PGX_GCP_OK_CONFIG_DONE );
					return( PGX_OK );
				}
			}
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_CONFIG_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );							
	}
	
	//#######################################################################
	//		S T A T U S   -   S Y N C
	//#######################################################################
	//---[ TX - Status Sync Control ]---
	#if ( PGX_GCP_STATUS_SYNC_ENABLE == PGX_ENABLE )
		_pgx_Uint8 pgx_gcp_status_sync( void ) {		//ritorna lo stato del buffer a remoto; verifica non possibile
			//--------------------------------------------------------------------------
			// Query receiver (RX) about buffer status value, than sync it on sender (TX).
			//--------------------------------------------------------------------------
			if( ( pgx_gcp_flag_engage == PGX_YES ) && ( pgx_gcp_flag_data_mode == PGX_NO ) ) {
				if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_STATUS_SYNC ) == PGX_OK ) {
					pgx_gcp_send_byte_serial( PGX_GCP_STATUS_WAITING );
					if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
						pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status = pgx_gcp_dbyte;	//update status on tx
						#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_SYNC == PGX_ENABLE ) )
							switch ( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status ) {
								case PGX_GCP_BUFFER_EMPTY :
								break;
								case PGX_GCP_BUFFER_INCOMPLETE :
								break;
								case PGX_GCP_BUFFER_FULL :
								break;
								case PGX_GCP_BUFFER_CRC :
								break;
//									case PGX_GCP_BUFFER_DECRYPTED :
//										pgx_lcd_hd44780_put_char( 0 , PGX_GCP_BUFFER_DECRYPTED );
//									break;
								case PGX_GCP_BUFFER_READ :
								break;
								default :
								break;
							}
						#endif
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
						#endif
						return( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status );
					}
				}
			}
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_STATUS_SYNC_FAILED , PGX_ERROR_ERROR );
			#endif
			return( PGX_NOK );
		}
	#endif
		
	//---[ RX - Status Sync Control ]---
	#if ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE )
		_pgx_Uint8 pgx_gcp_rx_status_sync ( void ) {
			//--------------------------------------------------------------------------
			#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_STATUS_ENABLE == PGX_ENABLE ) )
				PGX_GCP_LED_STATUS_LAT = PGX_ON;
			#endif
			#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_SYNC_REPLY == PGX_ENABLE ) )
			#endif
			pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_STATUS_SYNC_REPLY );								//rispondere con ':d' per richiedere la tx immediata dei dati
			if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
				if( pgx_gcp_dbyte == PGX_GCP_STATUS_WAITING ) {
					pgx_gcp_send_byte_serial( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status );	//send status to tx
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_VALUE == PGX_ENABLE ) )
					#endif
					#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_STATUS_ENABLE == PGX_ENABLE ) )
						PGX_GCP_LED_STATUS_LAT = PGX_OFF;
					#endif
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
					#endif
					return( PGX_OK );
				}
			}
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_STATUS_FAILED , PGX_ERROR_ERROR );
			#endif
			return( PGX_NOK );
		}
	#endif	

	//#######################################################################
	//		S T A T U S   -   M O D
	//#######################################################################
	//---[ TX - Status Mod Control ]---
	#if ( PGX_GCP_STATUS_MOD_ENABLE == PGX_ENABLE )
		_pgx_Uint8 pgx_gcp_status_mod( _pgx_Uint8 value ) {
			//--------------------------------------------------------------------------
			// Set an arbitrary status value and sync it in RX and TX.
			//--------------------------------------------------------------------------
			if( ( pgx_gcp_flag_engage == PGX_YES ) && ( pgx_gcp_flag_data_mode == PGX_NO ) ) {
				if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_STATUS_MOD ) == PGX_OK ) {
					//
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_MOD == PGX_ENABLE ) )
					#endif
					pgx_gcp_send_byte_serial( value );
					if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
						if( pgx_gcp_dbyte == value ) {
							pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status = value; //... e io  faccio qua.
							//pgx_gcp_send_byte_serial( PGX_GCP_STATUS_MOD_OK );	// che vuol dire "ok fai!" (in rx da implementare) //senza reply
							pgx_gcp_send_byte_serial( PGX_OK );	// che vuol dire "ok fai!" (in rx da implementare) //senza reply
							#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_MOD == PGX_ENABLE ) )
							#endif
							#if PGX_ERROR_IS_ENABLE
								pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
							#endif
							return( PGX_OK );
						}
						else {
							#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_MOD == PGX_ENABLE ) )
							#endif
						}
					}
				}
			}
			#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_MOD == PGX_ENABLE ) )
			#endif
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_STATUS_MOD_FAILED , PGX_ERROR_ERROR );
			#endif
			return( PGX_NOK );
		}
	#endif
	
	//---[ RX - Status Mod Control ]---		
	#if ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE )
		_pgx_Uint8 pgx_gcp_rx_status_mod( void ) {
			//--------------------------------------------------------------------------
			_pgx_Uint8 mtemp;
			
			#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_MOD_REPLY == PGX_ENABLE ) )
			#endif
			pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_STATUS_MOD_REPLY );
			//
			if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
				mtemp = pgx_gcp_dbyte;
				#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_MOD_REPLY == PGX_ENABLE ) )
				#endif
				pgx_gcp_send_byte_serial( mtemp );
				if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
					pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status = mtemp;
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_MOD == PGX_ENABLE ) )
					#endif
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
					#endif
					return( PGX_OK );
				}
				else {
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_MOD == PGX_ENABLE ) )
					#endif
				}
			}
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_MOD_STATUS_FAILED , PGX_ERROR_ERROR );
			#endif
			return( PGX_NOK );
		}
	#endif
	
	//#######################################################################
	//		S T R E A M I N G
	//#######################################################################
	//---[ TX - Streaming Control ]---
	_pgx_Uint8 pgx_gcp_streaming( _pgx_Uint8 mode ) {	//PGX_GCP_STREAMING_ON || PGX_GCP_STREAMING_OFF
		//--------------------------------------------------------------------------
		if( ( pgx_gcp_flag_engage == PGX_YES ) && ( pgx_gcp_flag_data_mode == PGX_YES ) ) {
			if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_STREAMING ) == PGX_OK ) {
				pgx_gcp_send_byte_serial( mode );
				if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
					if( pgx_gcp_dbyte == mode ) {
						pgx_gcp_flag_streaming = PGX_YES;
						#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_STREAMING_ENABLE == PGX_ENABLE ) )
							PGX_GCP_LED_STREAMING_LAT = PGX_ON;
						#endif
					}
					else {
						pgx_gcp_flag_streaming = PGX_NO;
						#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_STREAMING_ENABLE == PGX_ENABLE ) )
							PGX_GCP_LED_STREAMING_LAT = PGX_OFF;
						#endif
					}
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
					#endif
					return( PGX_OK );
				}
			}
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_STREAMING_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	//??? da verificare
	//---[ RX - Streaming Control ]---
	_pgx_Uint8 pgx_gcp_rx_streaming( void ) {
		//--------------------------------------------------------------------------
/* 		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_STREAMING_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_STREAMING_LAT = PGX_ON;
		#endif */
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STREAMING_REPLY == PGX_ENABLE ) )
		#endif
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_STREAMING_REPLY );
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
			if( pgx_gcp_dbyte == PGX_GCP_STREAMING_ON ) {
				pgx_gcp_flag_streaming = PGX_YES;
				pgx_gcp_send_byte_serial( PGX_GCP_STREAMING_ON );
				#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_STREAMING_ENABLE == PGX_ENABLE ) )
					PGX_GCP_LED_STREAMING_LAT = PGX_ON;
				#endif
			}
			else {
				pgx_gcp_flag_streaming = PGX_NO;
				pgx_gcp_send_byte_serial( PGX_GCP_STREAMING_OFF );	
				#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_STREAMING_ENABLE == PGX_ENABLE ) )
					PGX_GCP_LED_STREAMING_LAT = PGX_OFF;
				#endif
			}
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
			#endif
			return( PGX_OK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_STREAMING_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//#######################################################################
	//		F U N C T I O N S
	//#######################################################################
/*
	//---[ Save Byte ]---
	_pgx_Uint8 pgx_gcp_save_byte_buffer( void ) {	
		//--------------------------------------------------------------------------
		//Internal use.
		if( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status == PGX_GCP_BUFFER_FULL ) {		//pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_index = 0; lo azzerera' chi leggera' il buffer!
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_SAVE_BYTE_BUFFER_FAILED , PGX_ERROR_ERROR );
			#endif
			return( PGX_NOK );
		}
		pgx_gcp_bindex = pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_index;											//copio la posizione del vettore della config attuale in bindex, per chiarezza.
		*(_pgx_Uint8 *)(pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_ptr + pgx_gcp_bindex ) = pgx_gcp_dbyte;				//scrivo il dato	//ex: pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_ptr[ pgx_gcp_bindex ] = pgx_gcp_dbyte;							
		pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_index = ( pgx_gcp_bindex + 1 );									//salvo l'indice della posizione nel buffer del config attuale //punta alla prossima posizione in cui scrivere.
		if( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_index == pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_length ) { //sono gia' entrambi maggiori di una unita' rispetto al massimo valore acquisibile dall'indice
			if( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_mode != PGX_GCP_STRING ) {									//se sto scrivendo una stringa ed arrivo esattamnte in fondo con lo 0 a riempire il buffer, si setta due volte il buffer_full uno con la write-byte e l'altro con la send-string e nel mentre la read lo azzeera ad empty, quindi stampa 2 volte. Quindi con le stringhe qui non si setta il full .
				pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status = PGX_GCP_BUFFER_FULL;								//se sono arrivato in fondo al buffer setto il full!
			}
		}
		else {
			pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status = PGX_GCP_BUFFER_INCOMPLETE;
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
		#endif
		return( PGX_OK );
	}
*/
	
	//---[ Save Byte ]---
	_pgx_Uint8 pgx_gcp_save_byte_buffer( void ) {	
		//--------------------------------------------------------------------------
		//Internal use.
		#if ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE )
		#endif
		
		if( ( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status == PGX_GCP_BUFFER_EMPTY ) || 		//Se FULL non si sovrascrive; se READ bisogna prima azzerare indice etc... quindi ci pensa la set_empty()
			( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status == PGX_GCP_BUFFER_INCOMPLETE ) ) {
			//Write it!
			pgx_gcp_bindex = pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_index;											//copio la posizione del vettore della config attuale in bindex, per chiarezza.
			*(_pgx_Uint8 *)(pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_ptr + pgx_gcp_bindex ) = pgx_gcp_dbyte;				//scrivo il dato	//ex: pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_ptr[ pgx_gcp_bindex ] = pgx_gcp_dbyte;							
			pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_index = ( pgx_gcp_bindex + 1 );									//salvo l'indice della posizione nel buffer del config attuale //punta alla prossima posizione in cui scrivere.
			if( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_index == pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_length ) { //sono gia' entrambi maggiori di una unita' rispetto al massimo valore acquisibile dall'indice
				if( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_mode != PGX_GCP_STRING ) {									//se sto scrivendo una stringa ed arrivo esattamnte in fondo con lo 0 a riempire il buffer, si setta due volte il buffer_full uno con la write-byte e l'altro con la send-string e nel mentre la read lo azzeera ad empty, quindi stampa 2 volte. Quindi con le stringhe qui non si setta il full .
					pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status = PGX_GCP_BUFFER_FULL;								//se sono arrivato in fondo al buffer setto il full!
				}
			}
			else {
				pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status = PGX_GCP_BUFFER_INCOMPLETE;
			}
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
			#endif
			return( PGX_OK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_SAVE_BYTE_BUFFER_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );		
	}

	//---[ Rx Data Ready ]---
	_pgx_Uint8 pgx_gcp_rx_data_ready( void ) {
		//--------------------------------------------------------------------------
		for( ; pgx_gcp_rdr_index < ( PGX_GCP_CONFIGS_NUMBER + 1 ); pgx_gcp_rdr_index++ ) {
			if( pgx_gcp_v_config[ pgx_gcp_rdr_index ].xbuffer_status == PGX_GCP_BUFFER_FULL ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
				#endif
				return( pgx_gcp_rdr_index );
			}
		}
		pgx_gcp_rdr_index = 0;
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_DATA_READY_NO , PGX_ERROR_WARNING );
		#endif
		return PGX_GCP_RX_DATA_READY_NO;
		//return( PGX_NOK ); scrive male lcd rx  //???!!!
	}
	
	//---[ Rx Data Read ]---
	_pgx_Uint8 * pgx_gcp_rx_data_read( void ) {	//USARE QUESTA PER LEGGERE BUFFER o STRINGA, oppure la pgx_gcp_read() utente.
		//--------------------------------------------------------------------------
		if( pgx_gcp_v_config[ pgx_gcp_rdr_index ].xbuffer_status == PGX_GCP_BUFFER_FULL ) {
			pgx_gcp_v_config[ pgx_gcp_rdr_index ].xbuffer_status = PGX_GCP_BUFFER_EMPTY;
			pgx_gcp_v_config[ pgx_gcp_rdr_index ].xbuffer_index = 0;
			return( pgx_gcp_v_config[ pgx_gcp_rdr_index ].xbuffer_ptr );
		}
		return( 0 );		//no buffer ready (the function used to end without a value)
	}
	
	//---[ RX Set Empty ]---
	void pgx_gcp_rx_set_empty( void ) {
		//--------------------------------------------------------------------------
		// Checking for buffer "read" and set ALL them "empty".
		for( ; pgx_gcp_rde_index < ( PGX_GCP_CONFIGS_NUMBER + 1 ); pgx_gcp_rde_index++ ) {
			if( pgx_gcp_v_config[ pgx_gcp_rde_index ].xbuffer_status == PGX_GCP_BUFFER_READ ) {
				pgx_gcp_v_config[ pgx_gcp_rde_index ].xbuffer_status = PGX_GCP_BUFFER_EMPTY;
				pgx_gcp_v_config[ pgx_gcp_rde_index ].xbuffer_index = 0;
			}
		}
		pgx_gcp_rde_index = 0;
	}
	
	//---[ Tx Byte Serial ]---
	_pgx_Uint8 pgx_gcp_send_byte_serial( _pgx_Uint8 sbyte ) {		
		//--------------------------------------------------------------------------
		//Internal use.
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_TX_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_TX_LAT = PGX_ON;
		#endif
		while( BusyUSART() );
		WriteUSART( sbyte );
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_TX_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_TX_LAT = PGX_OFF;
		#endif
		return( PGX_OK );
	}
	 
	//---[ Read Byte Serial ]---
	_pgx_Uint8 pgx_gcp_read_byte_serial( _pgx_Uint16 tdelay ) { //Blocking (streaming) or NOT-Blocking
		//--------------------------------------------------------------------------
		//Internal use.
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RX_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_RX_LAT = PGX_ON;
		#endif		
		while( 1 ) {
			if( DataRdyUSART() ) { //DataRdyUSART() ret 1 if data is present.
				pgx_gcp_dbyte = ReadUSART();
				#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RX_ENABLE == PGX_ENABLE ) )
					PGX_GCP_LED_RX_LAT = PGX_OFF;
				#endif
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
				#endif
				return( PGX_OK );
			}
			else {
				if( pgx_gcp_flag_streaming ) {
					continue; //Blocking
				}		
				else { //NOT-Blocking
					pgx_delay_msec( 1 );
					tdelay--;
					if( !tdelay ) {
						#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_RX_ENABLE == PGX_ENABLE ) )
							PGX_GCP_LED_RX_LAT = PGX_OFF;
						#endif
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_READ_BYTE_SERIAL_TIMEOUT , PGX_ERROR_WARNING );
						#endif
 						 #if ( PGX_GCP_AUTORESET_TIMEOUT == PGX_ENABLE )
							 if( pgx_gcp_flag_tx == PGX_YES ) {	//TX reset remote ad local
								 pgx_gcp_reset( );
							 }
							 if( pgx_gcp_flag_tx == PGX_NO ) {		//RX reset only local
								 pgx_gcp_reset_local( );
							 } 
						 #endif
						return( PGX_NOK );
					}
				}
			}
		}
	}
	
	//---[ Tx Control Byte ]---
	_pgx_Uint8 pgx_gcp_tx_control_byte( _pgx_Uint8 control ) {
		//--------------------------------------------------------------------------
		//Internal use.
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_ESCAPE == PGX_ENABLE ) )
		#endif
		//---[ Tx Escape ]---
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_ESCAPE );
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_TX ) == PGX_OK ) {
			if( pgx_gcp_dbyte == PGX_GCP_CONTROL_ESCAPE_REPLY ) {
				switch( control ) {
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_RESET == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_RESET :
						break;
					#endif
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_ENGAGE == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_ENGAGE :
						break;
					#endif
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_ENGAGE_END == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_ENGAGE_END :
						break;
					#endif
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_DATA == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_DATA :
						break;
					#endif
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_DATA_END == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_DATA_END :
						break;
					#endif
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CONFIG == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_CONFIG :
						break;
					#endif
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_SYNC == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_STATUS_SYNC :
						break;
					#endif
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_MOD == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_STATUS_MOD :
						break;
					#endif
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_REQUEST == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_REQUEST :
						break;
					#endif
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CRC == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_CRC :
						break;
					#endif
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_VERSION == PGX_ENABLE ) )
						case PGX_GCP_CONTROL_VERSION :
						break;
					#endif
				}
				//---[ Tx Control ]---
				pgx_gcp_send_byte_serial( control );						
				if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
					if( pgx_gcp_dbyte == ( control + PGX_GCP_REPLY_OFFSET_ADD ) ) {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
					#endif
					return( PGX_OK );
					}
 					else{
						//se ritorna un reply diverso da quello atteso
						// #if ( PGX_GCP_AUTORESET_CONTROLBYTE_ENABLE == PGX_ENABLE )
							// if( pgx_gcp_reset() == PGX_OK ) {
								// #if PGX_ERROR_IS_ENABLE
									// pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_CONTROLBYTE_RESETTED , PGX_ERROR_WARNING );
								// #endif
								// return( PGX_NOK );
							// }
						// #endif
					}
				}
			}
 			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_TX_CONTROL_FAILED , PGX_ERROR_ERROR );
			#endif
			return( PGX_NOK );
		}
  		// #if ( PGX_GCP_AUTORESET_CONTROLBYTE_ENABLE == PGX_ENABLE )
			// if( pgx_gcp_reset() == PGX_OK ) {
				// #if PGX_ERROR_IS_ENABLE
					// pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_CONTROLBYTE_RESETTED , PGX_ERROR_WARNING );
				// #endif
				// return( PGX_NOK );
			// }
		// #endif
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_CONTROLBYTE_RESET_FAIL , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
		
	//---[ Tx Buffer Control ]---
	_pgx_Uint8 pgx_gcp_tx_buffer( _pgx_Uint8 * tbuffer ) {		
		//--------------------------------------------------------------------------
		_pgx_Uint16 idx;
		
		if( ( pgx_gcp_flag_engage == PGX_YES ) && ( pgx_gcp_flag_data_mode == PGX_YES ) ) {
			for( idx = 0; idx < pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_length; idx++ ) {			//i buffer devono esere uguali
				#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_TX_BUFFER == PGX_ENABLE ) )
				#endif
				pgx_gcp_send_byte_serial( tbuffer[ idx ] );
				if  ( tbuffer[idx] == PGX_GCP_CONTROL_ESCAPE )
					pgx_gcp_send_byte_serial( tbuffer[ idx ] );
			}
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
			#endif
			return( PGX_OK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_TX_BUFFER_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//---[ Tx String Control ]---
	_pgx_Uint8 pgx_gcp_tx_string( _pgx_Uint8 * tstring ) {		
		//--------------------------------------------------------------------------
		//String must be null terminated.
		_pgx_Uint16 sidx = 0;

		if( ( pgx_gcp_flag_engage == PGX_YES ) && ( pgx_gcp_flag_data_mode == PGX_YES ) ) {
			while( tstring[ sidx ] ) {
				pgx_gcp_send_byte_serial( tstring[ sidx ] );
				if ( tstring[ sidx ] == PGX_GCP_CONTROL_ESCAPE )
					pgx_gcp_send_byte_serial( tstring[ sidx++ ] );
				//sidx++;
			}
			pgx_gcp_send_byte_serial( 0 );	//add null to terminate string
			pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_index--;	//one step back to sync length for crc 
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
			#endif
			return( PGX_OK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_TX_STRING_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//#######################################################################
	//		R X
	//#######################################################################
	//---[ Rx ]---
	_pgx_Uint8 pgx_gcp_rx( void ) {		//BLOCKING (streaming)or NOT BLOCKING!!! Verifica per il tempo ( PGX_GCP_TIMEOUT_MS ) se e' arrivato un byte e ritorna... richiamarla a ciclo dal main... Se BYTEDELAY=0 bloccante fino alla ricezione di un byte.
		//--------------------------------------------------------------------------
		while( 1 ) {
			pgx_gcp_rx_set_empty();
			if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_RX ) == PGX_OK ) {
				//---[ Escape ]---
				if( pgx_gcp_dbyte == PGX_GCP_CONTROL_ESCAPE ) {
					//--------------------------------------------------------------------------
					//---[ Control Mode ]-------------------------------------------------------
					//--------------------------------------------------------------------------
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_ESCAPE_REPLY == PGX_ENABLE ) )
					#endif
					pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_ESCAPE_REPLY );
					if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
						//--------------------------------------------------------------------------
						//---[ Any Status ]---
						//--------------------------------------------------------------------------
						if( pgx_gcp_dbyte == PGX_GCP_CONTROL_RESET ) {
							//---[ Reset  ]---
							return( pgx_gcp_rx_reset() );
						}
						if( pgx_gcp_dbyte == PGX_GCP_CONTROL_VERSION ) {
							//---[ Version Check ]---
							return( pgx_gcp_rx_version() );
						}
						if( pgx_gcp_dbyte == PGX_GCP_CONTROL_COMMAND ) {
							//---[ Command ]---
							//chiamare i puntatori a funzione per eseguire i comandi com feedback verso tx
							//typedef		void (* pgx_Uint8(_cb_ptr)(void);
							//aggiungere comandi utente (callback )da passare a remoto #16
							return( pgx_gcp_rx_command() );
						}
						//--------------------------------------------------------------------------
						//---[ Status NOT Engaged ]---
						//--------------------------------------------------------------------------
						if( pgx_gcp_flag_engage == PGX_NO ) {
							//---[ Engage ]---
							if( pgx_gcp_dbyte == PGX_GCP_CONTROL_ENGAGE ) {
								return( pgx_gcp_rx_engage() );
							}
						}
						//--------------------------------------------------------------------------
						//---[ Status Engaged - Data Mode Independently ]---
						//--------------------------------------------------------------------------
						else {
							//---[ Config ]---
							if( pgx_gcp_dbyte == PGX_GCP_CONTROL_CONFIG) {
								return( pgx_gcp_rx_config() );
							}
							//--------------------------------------------------------------------------
							//---[ Status Engaged && Data-Mode ]---
							//--------------------------------------------------------------------------
							if( pgx_gcp_flag_data_mode == PGX_YES ) {
								//---[ Escape-Char ]---
								if( pgx_gcp_dbyte == PGX_GCP_CONTROL_ESCAPE ) { //"Escape-char" as valid data.
									return( pgx_gcp_rx_escape() );
								}
								//---[ Data End ]---
								if( pgx_gcp_dbyte == PGX_GCP_CONTROL_DATA_END ) {
									return( pgx_gcp_rx_data_end() );
								}
							}
							//--------------------------------------------------------------------------
							//---[ Status Engaged but NO-Data-Mode ]---
							//--------------------------------------------------------------------------
							else {
								//---[ Data ]---
								if( pgx_gcp_dbyte == PGX_GCP_CONTROL_DATA ) {
									return( pgx_gcp_rx_data() );
								}
								//---[ Engage End ]---
								if( pgx_gcp_dbyte == PGX_GCP_CONTROL_ENGAGE_END ) {
									return( pgx_gcp_rx_engage_end() );
								}
								//---[ Status Sync ]---
								#if ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE )
									if( pgx_gcp_dbyte == PGX_GCP_CONTROL_STATUS_SYNC ) {
										return( pgx_gcp_rx_status_sync() );
									}
								#endif
								//---[ Status Mod ]---		
								#if ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE )
									if( pgx_gcp_dbyte == PGX_GCP_CONTROL_STATUS_MOD ) {
										return( pgx_gcp_rx_status_mod() );
									}
								#endif
								//---[ Request ]---
								#if ( PGX_GCP_REQUEST_ENABLE == PGX_ENABLE )
									if( pgx_gcp_dbyte == PGX_GCP_CONTROL_REQUEST ) {
										return( pgx_gcp_rx_request() );
									}
								#endif
								//---[ Crc ]---
								#if ( PGX_GCP_CRC_ENABLE == PGX_ENABLE )	
									if( pgx_gcp_dbyte == PGX_GCP_CONTROL_CRC ) {
										return( pgx_gcp_rx_crc() );
									}
								#endif
							}
						}
					}
					else {
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_CONTROL_TIMEOUT , PGX_ERROR_WARNING );
						#endif
						return( PGX_NOK );
					}
				}	
				else {
					//--------------------------------------------------------------------------
					//---[ Data Mode ]----------------------------------------------------------
					//--------------------------------------------------------------------------
					if( pgx_gcp_flag_engage == PGX_YES ) {	//evita scrivere byte sporchi all'accensione!!!!!!!!!!
						if( pgx_gcp_flag_streaming == PGX_YES ) {
							return( pgx_gcp_dbyte ); 		//meglio passare il ptr &pgx_gcp_dbyte?
						}
						else {
							pgx_gcp_save_byte_buffer( );		//Save data byte in buffer (no streaming)
						}
					}
				}
			}
			else {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_BYTE_TIMEOUT , PGX_ERROR_WARNING );
				#endif
				//return(  PGX_GCP_ERROR_RX_BYTE_TIMEOUT );	//NO "byte: control or data" on rx buffer over waiting time!
				return( PGX_NOK );
			}
		}
	}

	//---[ RX - Escape ]---
	_pgx_Uint8 pgx_gcp_rx_escape( void ) {
		//--------------------------------------------------------------------------
		if( pgx_gcp_flag_streaming == PGX_YES ) {
			return( pgx_gcp_dbyte );
		}
		else {
			pgx_gcp_save_byte_buffer( );
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
			#endif
			return( PGX_OK );
		}
	}
	
	//#######################################################################
	//		C R C
	//#######################################################################
	#if ( PGX_GCP_CRC_ENABLE == PGX_ENABLE )
		//---[ TX - Crc Control ]---
		_pgx_Uint8 pgx_gcp_crc( _pgx_Uint8 * cbuffer, _pgx_Uint16 cbuffer_length ) {			//buffer trasmesso	//da utilizzare prima della read che azzera "index" e setta "empty"!!!	
			//--------------------------------------------------------------------------	//la lunghezza potra' essere di tutto il buffer o, nel caso di una stringa piu' corta del buffer, la lunghezza della sola stringa (ovviamente dovra' essere chiamata la "set_full" ed in rx si usera' (sempre?) l'"index -1" come lunghezza su cui fare la crc.
			_pgx_Uint16 i;
			
			if( ( pgx_gcp_flag_engage == PGX_YES ) && ( pgx_gcp_flag_data_mode == PGX_NO ) ) {
				if( pgx_gcp_crc32_calc( cbuffer, cbuffer_length ) == PGX_OK ) { 			//Adesso in pgx_gcp_crc32_local.Val c'e' la crc da 32bit del buffer trasmesso; non verifichiamo cosa ritorna la crc32...
					#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CRC_ENABLE == PGX_ENABLE ) )
						PGX_GCP_LED_CRC_LAT = PGX_ON;
					#endif
					if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_CRC ) == PGX_OK ) {
						for( i = 0; i < 4; i++ ) {
							#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CRC_BYTE == PGX_ENABLE ) )
							#endif
							pgx_gcp_send_byte_serial( pgx_gcp_crc32_local.v[ i ] );
							if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) != PGX_OK ) {
								#if PGX_ERROR_IS_ENABLE
									pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_CRC_TX_FAILED , PGX_ERROR_ERROR );
								#endif
								return( PGX_NOK );
							}	
						}
						if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_CRC ) == PGX_OK ) {
							//if( pgx_gcp_dbyte == PGX_GCP_CRC_OK ) {
							if( pgx_gcp_dbyte == PGX_OK ) {
								#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CRC_OK == PGX_ENABLE ) )
								#endif
								#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CRC_ENABLE == PGX_ENABLE ) )
									PGX_GCP_LED_CRC_LAT = PGX_OFF;
								#endif
								#if PGX_ERROR_IS_ENABLE
									pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
								#endif
								
								pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status = PGX_GCP_BUFFER_CRC;
								//fatto
								//pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status = PGX_GCP_BUFFER_CRC;
								//oppure chiamare la sync (ma attenzione che e' disabilitabiile!!!)...
								// ... ed in tal caso, alla 1016 aggingere
								// case PGX_GCP_BUFFER_CRC :
									// pgx_lcd_hd44780_put_char( 0 , PGX_GCP_BUFFER_CRC );
								// break;
								
								
								
								//return( PGX_OK );
								//return( PGX_GCP_CRC_OK ); //??? PGX_YES
								return( PGX_OK ); //??? PGX_YES
							}
							else {
								#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_STATUS_MOD == PGX_ENABLE ) )
								#endif
								#if PGX_ERROR_IS_ENABLE
									pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_CRC_COMPARE_FAILED , PGX_ERROR_ERROR );
								#endif
								return( PGX_NOK );
							}
						}
					}
				}
			}
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_CRC32_CANNOT_MATH , PGX_ERROR_ERROR );
			#endif
			return( PGX_NOK );
		}
		
		//---[ RX - Crc ]---
		_pgx_Uint8 pgx_gcp_rx_crc( void ) {
		//--------------------------------------------------------------------------
			_pgx_Uint8 c;
				
			#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CRC_ENABLE == PGX_ENABLE ) )
				PGX_GCP_LED_CRC_LAT = PGX_ON;
			#endif
			#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CRC_REPLY == PGX_ENABLE ) )
			#endif
			pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_CRC_REPLY );
			for( c = 0; c < 4; c++ ) {
				if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_CRC ) == PGX_OK ) {
					pgx_gcp_crc32_remote.v[ c ] = pgx_gcp_dbyte;
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_WAITING_DATA == PGX_ENABLE ) )
					#endif
					pgx_gcp_send_byte_serial( PGX_GCP_WAITING_DATA );
				}
				else {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_CRC_TIMEOUT , PGX_ERROR_ERROR );
					#endif
					return( PGX_NOK );
				}
			}
			pgx_gcp_crc32_calc( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_ptr, ( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_index - 1 ) );	//calcolo crc locale buffer attivo, usando come lunghezza, non quella del buffer ma quella dell'"index - 1", cosi' da poterlo calcolare anche per le stringhe piu' corte della lunghezza del buffer intero, dopo aver usato la "set_full".
			if( ( pgx_gcp_crc32_local.Val - pgx_gcp_crc32_remote.Val ) == 0 ) {
				#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CRC_OK == PGX_ENABLE ) )
				#endif
				#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CRC_ENABLE == PGX_ENABLE ) )
					PGX_GCP_LED_CRC_LAT = PGX_OFF;
				#endif
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
				#endif
				pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_status = PGX_GCP_BUFFER_CRC;
				//pgx_gcp_send_byte_serial( PGX_GCP_CRC_OK );
				pgx_gcp_send_byte_serial( PGX_OK );
				return( PGX_OK );
			}
			else {
				#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CRC_FAILED == PGX_ENABLE ) )
				#endif
				pgx_gcp_send_byte_serial( PGX_GCP_ERROR_CRC_FAILED );
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_CRC_COMPARE_FAILED , PGX_ERROR_ERROR );
				#endif
				return( PGX_NOK );
			}
		}
	
		//---[ Crc32 ]---
		_pgx_Uint8 pgx_gcp_crc32_calc( _pgx_Uint8 * cbuffer, _pgx_Uint16 cbuffer_length ) {      // mi hai detto generica e se generica deve essere allora generico puntatore a buffer e generica lunghezza.
			//--------------------------------------------------------------------------
			//Internal use.
			_pgx_Uint16 m;
			
			if( cbuffer_length < 1 ) {    // così escludiamo gli stream //??? verificare condizione: ora c'e' un flag...
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_CRC32_CANNOT_MATH , PGX_ERROR_ERROR );
				#endif
				return( PGX_NOK );
			}
			//CRC-32 IEEE 802.3 (zlib): poly 0xEDB88320 reflected, init/xorout 0xFFFFFFFF.
			//Bitwise (no lookup table, saves program memory). Same algorithm as Gim. See SYNC/COMM_CONTRACT.md 2.4.
			//Test vector: "123456789" -> 0xCBF43926.
			pgx_gcp_crc32_local.Val = 0xFFFFFFFF;
			for( m = 0; m < cbuffer_length ; m++ ) {
				_pgx_Uint8 bit;
				pgx_gcp_crc32_local.Val ^= *( cbuffer + m );
				for( bit = 0; bit < 8; bit++ ) {
					if( pgx_gcp_crc32_local.Val & 1 ) {
						pgx_gcp_crc32_local.Val = ( pgx_gcp_crc32_local.Val >> 1 ) ^ 0xEDB88320;
					}
					else {
						pgx_gcp_crc32_local.Val >>= 1;
					}
				}
			}
			pgx_gcp_crc32_local.Val ^= 0xFFFFFFFF;
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
			#endif
			return( PGX_OK );
		}		
	#endif
		
	//#######################################################################
	//		R E Q U E S T
	//#######################################################################
	
	#if ( PGX_GCP_REQUEST_ENABLE == PGX_ENABLE )
		//---[ RX - Request Set ]---
		void pgx_gcp_request_set( _pgx_Uint8 qvalue ) {	//PGX_YES or PGX_NO
			//--------------------------------------------------------------------------
			//User set flag PGX_YES or PGX_NO by this function.
			//Tx ask rx flag value by Request-Control.
			//If flag is set, they run pgx_gcp_engage_end() togheter.
			//
			#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_REQUEST == PGX_ENABLE ) )
			#endif
			pgx_gcp_flag_request = qvalue;
		}
		
		//---[ TX - Request Control ]---
		_pgx_Uint8 pgx_gcp_request( void ) {
			//--------------------------------------------------------------------------
			_pgx_Uint8 qtemp;
			
			if( ( pgx_gcp_flag_engage == PGX_YES ) && ( pgx_gcp_flag_tx == PGX_YES ) && ( pgx_gcp_flag_data_mode == PGX_NO ) ) {
				if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_REQUEST ) == PGX_OK ) {
					if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
						//pgx_gcp_dbyte = qtemp;
						qtemp = pgx_gcp_dbyte;
						pgx_gcp_send_byte_serial( qtemp );
						if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
							if( pgx_gcp_dbyte == PGX_OK ) {
								pgx_gcp_engage_end( );	//Tx release channel occupation and clear tx flag.
								pgx_gcp_flag_tx = PGX_NO;
								#if PGX_ERROR_IS_ENABLE
									pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
								#endif
								return( PGX_OK );
							}
						}		
					}						
				}
			}
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_REQUEST_FAILED , PGX_ERROR_ERROR );
			#endif
			return( PGX_NOK );
		}
		
		//---[ RX - Request ]---
		_pgx_Uint8 pgx_gcp_rx_request( void ) {
			//--------------------------------------------------------------------------
			pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_REQUEST_REPLY );
			pgx_gcp_send_byte_serial( pgx_gcp_flag_request );
			if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
				if( pgx_gcp_dbyte == pgx_gcp_flag_request ) {
					pgx_gcp_flag_request = PGX_NO;
					//il flag_tx lo setta l'engage e lo cancella il tx qua sopra
					pgx_gcp_send_byte_serial( PGX_OK );
					//Now rx can call engage then transmit.
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
					#endif
					return( PGX_OK );
				}
			}
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_REQUEST_FAILED , PGX_ERROR_ERROR );
			#endif
			return( PGX_NOK );
		}
	#endif
	
	//#######################################################################
	//		C O M M A N D
	//#######################################################################
	//---[ TX - Command Control ]---
	_pgx_Uint8 pgx_gcp_command( _pgx_Uint8 command ) {	
		//--------------------------------------------------------------------------
		if( pgx_gcp_flag_engage == PGX_YES ) {
			if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_COMMAND ) == PGX_OK ) {
				#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_COMMAND_ENABLE == PGX_ENABLE ) )
					PGX_GCP_LED_COMMAND_LAT = PGX_ON;
				#endif
				pgx_gcp_send_byte_serial( command );
				if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
					if( pgx_gcp_dbyte == command ) {
						//pgx_gcp_send_byte_serial( PGX_GCP_COMMAND_OK );
						pgx_gcp_send_byte_serial( PGX_OK );
						
						//utilizzare qua parametro command, se necessario...
						
						#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_CONFIG_NUMBER == PGX_ENABLE ) )
						#endif
						#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_CONFIG_ENABLE == PGX_ENABLE ) )
							PGX_GCP_LED_COMMAND_LAT = PGX_OFF;
						#endif
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
						#endif
						return( PGX_OK );
					}
				}
			}
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_COMMAND_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//---[ RX - Command ]---
	_pgx_Uint8 pgx_gcp_rx_command( void ) {
		//--------------------------------------------------------------------------
		_pgx_Uint8 ctemp;
		
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_COMMAND_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_COMMAND_LAT = PGX_ON;
		#endif
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_COMMAND_REPLY == PGX_ENABLE ) )
		#endif
		pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_COMMAND_REPLY );
		if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
			ctemp = pgx_gcp_dbyte;
			pgx_gcp_send_byte_serial( ctemp );
			if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
				//if( pgx_gcp_dbyte == PGX_GCP_COMMAND_OK ) {
				if( pgx_gcp_dbyte == PGX_OK ) {
					
					//utilizzare qua "ctemp" che contiene il parametro command ricevuto...
					//Asy will work here...
					
					#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_COMMAND_NUMBER_REPLY == PGX_ENABLE ) )
					#endif
					#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_COMMAND_ENABLE == PGX_ENABLE ) )
						PGX_GCP_LED_COMMAND_LAT = PGX_OFF;
					#endif 
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
					#endif
					//return( PGX_GCP_OK_CONFIG_DONE );
					return( PGX_OK );
				}
			}
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_COMMAND_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );							
	}
	
	//#######################################################################
	//		U S E R   F U N C T I O N
	//#######################################################################
	//---[ User Send Buffer/String ]---
	_pgx_Uint8 pgx_gcp_send( void * buffer_pointer, _pgx_Uint8 config, _pgx_Uint8 crc_flag ) {
		//--------------------------------------------------------------------------	
		//	<* user-buffer-ptr>, PGX_GCP_CONFIG_xx, PGX_CRC_ON/OFF
		//	User must call only engage() before.
		//--------------------------------------------------------------------------
		//	con le stringhe bisogna avere la status_mod... verificare.
		if( pgx_gcp_flag_engage == PGX_YES ) {
			//data
			if( pgx_gcp_flag_data_mode == PGX_NO ) {
				if( pgx_gcp_data() != PGX_OK ) {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_DATA_FAILED , PGX_ERROR_ERROR );
					#endif
					return( PGX_NOK );
				}
			}	
			//config
			if( pgx_gcp_config( config ) != PGX_OK ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_CONFIG_FAILED , PGX_ERROR_ERROR );
				#endif
				return( PGX_NOK );
			}
			//buffer
			if( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_mode == PGX_GCP_BUFFER ) {
				if( pgx_gcp_tx_buffer( buffer_pointer ) != PGX_OK ) {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_TX_BUFFER_FAILED , PGX_ERROR_ERROR );
					#endif
					return( PGX_NOK );
				}
			}
			//string
			if( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_mode == PGX_GCP_STRING ) {
				if( pgx_gcp_tx_string( buffer_pointer ) != PGX_OK ) {
					#if PGX_ERROR_IS_ENABLE
						pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_TX_STRING_FAILED , PGX_ERROR_ERROR );
					#endif
					return( PGX_NOK );
				}
			}
			//data_end
			if( pgx_gcp_data_end() != PGX_OK ) {
				#if PGX_ERROR_IS_ENABLE
					pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_DATA_END_FAILED , PGX_ERROR_ERROR );
				#endif
				return( PGX_NOK );
			}
			//status_mod //???
			#if ( PGX_GCP_STATUS_MOD_ENABLE == PGX_ENABLE )
				if( pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_mode == PGX_GCP_STRING ) {
					if( pgx_gcp_status_mod( PGX_GCP_BUFFER_FULL ) != PGX_OK ) {
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_STATUS_MOD_FAILED , PGX_ERROR_ERROR );
						#endif
						return( PGX_NOK );
					}
				}
			#endif
			//crc
			#if ( PGX_GCP_CRC_ENABLE == PGX_ENABLE )
				if( crc_flag == PGX_YES ) {
					if( pgx_gcp_crc( buffer_pointer, pgx_gcp_v_config[ config ].xbuffer_length ) != PGX_OK ) {
						//pgx_gcp_v_config[ config ].xbuffer_length per i buffer; gestire per le stringhe
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_CRC_FAILED , PGX_ERROR_ERROR );
						#endif
						return( PGX_NOK );
					}
				}
			#endif
			//
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
			#endif
			return( PGX_OK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_ENGAGE_NO , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//---[ User Data Read ]---
	//_pgx_Uint8 *	pgx_gcp_read( void ) {
	_pgx_Uint8	pgx_gcp_read( void ) {
		//--------------------------------------------------------------------------
		// Checking for buffer "full" and set only it "read".
		// Return a ptr to the first full buffer/string user data struct.
		if( pgx_gcp_flag_engage == PGX_YES ) {
			for( ; pgx_gcp_rdu_index < ( PGX_GCP_CONFIGS_NUMBER + 1 ); pgx_gcp_rdu_index++ ) {
				#if ( PGX_GCP_CRC_ENABLE == PGX_ENABLE )
					if( pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_status == PGX_GCP_BUFFER_CRC ) {	//CRC
						pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_status = PGX_GCP_BUFFER_READ;
						//pgx_lcd_hd44780_put_char( 0 , pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_status );
						//Fill user struct
						pgx_gcp_udata.uconf = pgx_gcp_rdu_index;
						pgx_gcp_udata.uptr = pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_ptr;
						pgx_gcp_udata.ulen = ( pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_index - 1 );	// index for buffer and string (no .length)
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
						#endif
						//return( &pgx_gcp_udata );
						return( PGX_OK );
					}
				#else
					if( pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_status == PGX_GCP_BUFFER_FULL ) { //FULL
						pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_status = PGX_GCP_BUFFER_READ;
						//pgx_lcd_hd44780_put_char( 0 , pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_status );
						//Fill user struct
						pgx_gcp_udata.uconf = pgx_gcp_rdu_index;
						pgx_gcp_udata.uptr = pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_ptr;
						pgx_gcp_udata.ulen = ( pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_index - 1 );	// index for buffer and string (no .length)
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
						#endif
						//return( &pgx_gcp_udata );
						return( PGX_OK );
					}
				#endif
			}
			pgx_gcp_rdu_index = 0;
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_RX_DATA_READY_NO , PGX_ERROR_WARNING );
			#endif
			return( PGX_NOK );
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_ENGAGE_NO , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );		
	}
	
#endif
		
		
		


//strlen in rx se funziona...
//r307 e r270 tempi reset
//tx a richiesta o continua
//autoreset non funziona se si schianta l'rx dentro il controllo config o crc perche' e' messa solo dentro la send-control; nella control ci sono 2 autoreset...

//se crc abilitata la read-user deve leggere non il full, ma il crc-ok




	

		
		
	
	
		
				

 
 
 
 
 
 
 
 //main
 //#################################################################################
//#################################################################################
//#################################################################################
//GCP - General Communication Protocol
//main_TX.c
//#################################################################################
//#################################################################################
//#################################################################################

/*

#include "pgx_main.h"

#define	PGX_GCP_DEBUG_DELAY				1
#define	PGX_GCP_DEBUG_DELAY_TIME1		500
#define	PGX_GCP_DEBUG_DELAY_TIME2		3000
void main( void ) {

	_pgx_Uint8 buffer_to_tx[ 4 ] = "aaa";			//buffer creati dell' utente con stesse dimensioni del pgx_gcp_buffer_rx_1[5] del protocollo opposto
	_pgx_Uint8 mys[ 4 ];
	_pgx_Uint16 num = 0;
	
	pgx_initialize( );
	pgx_serial_open();
 	pgx_gcp_init( );
	//pgx_lcd_hd44780_put_char( 0 , 'T' );
	//pgx_delay_sec( 1 );
	//if( PGX_GCP_DEBUG_DELAY ) pgx_delay_msec( PGX_GCP_DEBUG_DELAY_TIME1 );
	
		pgx_gcp_engage( );
	while( 1 ) {
																				
		
		la crc da togliere !!! modulo a parte (anche se funzionava... :(   
		
		
		pgx_gcp_send( itoa( num, mys ), PGX_GCP_CONFIG_01, PGX_GCP_CRC_ON );
		num++;																		
		//pgx_gcp_status_sync( );
																				
		//pgx_gcp_crc( buffer_to_tx, 3 );
																				
		
		pgx_delay_sec( 1 );
		//pgx_gcp_reset( );
	}										
		pgx_gcp_engage_end( );
	PGX_HALT;
}

*/

//#################################################################################
//#################################################################################
//#################################################################################
//GCP - General Communication Protocol
//main_RX.c
//#################################################################################
//#################################################################################
//#################################################################################

/*

#include "pgx_main.h"

void main( void ) {
	//_pgx_Uint8	mystr[ 6 ];
	
	pgx_initialize( );
	pgx_gcp_init( );
	pgx_serial_open( );
	//pgx_lcd_hd44780_put_char( 0 , 'R' );
	//pgx_delay_sec( 1 );
	
 	while( 1 ) {
		pgx_gcp_rx();
		
		if( pgx_gcp_read() != PGX_NOK ) {
			
		pgx_delay_sec( 1 );
		}
		
		
		//pgx_lcd_hd44780_write_string( 0 , ( itoa( pgx_gcp_udata.ulen, mystr ) ) );
		
		//_pgx_Uint8 *	pgx_gcp_read( void ) {
		//pgx_gcp_udata.uconf = pgx_gcp_rdu_index;
		//pgx_gcp_udata.uptr = pgx_gcp_v_config[ pgx_gcp_rdu_index ].xbuffer_ptr;
		//pgx_gcp_udata.len = ( p
					
					
		//if( pgx_gcp_rx_data_ready() != PGX_GCP_RX_DATA_READY_NO ) {
			//pgx_lcd_hd44780_put_char( 0 , pgx_gcp_nconfig + 48 );				//config attuale !!!
			//pgx_lcd_hd44780_put_char( 0 , rdr + 48 );						//config attuale !!!
			//pgx_lcd_hd44780_write_string( 0 , pgx_gcp_v_config[ 0 ].xbuffer_ptr );	//ok	???
			//pgx_lcd_hd44780_write_string( 0 , pgx_gcp_v_config[ 1 ].xbuffer_ptr );	//atroie
			//*(_pgx_int16 *)(pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_ptr + 2) = 0;
			//pgx_lcd_hd44780_write_string( 0 , pgx_gcp_v_config[ pgx_gcp_nconfig ].xbuffer_ptr );
			//pgx_lcd_hd44780_write_string( 0 , pgx_gcp_rx_data_read() );	//ok	???
			//pgx_lcd_hd44780_put_char( 0 , *pgx_gcp_rx_data_read() );
			//pgx_lcd_hd44780_write_string( 0 , pgx_gcp_rx_data_read() );
		//}
	}
	PGX_HALT;
}



*/




/*






/*

#include "pgx_main.h"

#define	PGX_GCP_DEBUG_DELAY				1
#define	PGX_GCP_DEBUG_DELAY_TIME1		500
#define	PGX_GCP_DEBUG_DELAY_TIME2		3000
void main( void ) {

	_pgx_Uint8 buffer_to_tx[ 3 ] = "jj\0";			//buffer creati dell' utente con stesse dimensioni del pgx_gcp_buffer_rx_1[5] del protocollo opposto
	
	pgx_initialize( );
	pgx_serial_open();
 	pgx_gcp_init( );
	//pgx_lcd_hd44780_put_char( 0 , 'T' );
	//pgx_delay_sec( 1 );
	
	while( 1 ) {
												if( PGX_GCP_DEBUG_DELAY ) pgx_delay_msec( PGX_GCP_DEBUG_DELAY_TIME1 );
		if( pgx_gcp_engage() != PGX_OK ) {	
												if( PGX_GCP_DEBUG_DELAY ) pgx_delay_msec( PGX_GCP_DEBUG_DELAY_TIME1 );
			pgx_gcp_reset( );
		}
		else {
			pgx_gcp_config( 1 );
												if( PGX_GCP_DEBUG_DELAY ) pgx_delay_msec( PGX_GCP_DEBUG_DELAY_TIME1 );
			pgx_gcp_data( );
												if( PGX_GCP_DEBUG_DELAY ) pgx_delay_msec( PGX_GCP_DEBUG_DELAY_TIME1 );
			pgx_gcp_tx_string( buffer_to_tx );
			//pgx_gcp_tx_buffer( buffer_to_tx );
			//pgx_gcp_send_byte_serial( buffer_to_tx[ 2 ] );
			//pgx_gcp_send_byte_serial( buffer_to_tx[ 3 ] );
												if( PGX_GCP_DEBUG_DELAY ) pgx_delay_msec( PGX_GCP_DEBUG_DELAY_TIME1 );
			pgx_gcp_data_end( );
			//pgx_gcp_status_mod( PGX_GCP_BUFFER_FULL );
												if( PGX_GCP_DEBUG_DELAY ) pgx_delay_msec( PGX_GCP_DEBUG_DELAY_TIME1 );
			pgx_gcp_status_sync( );
												if( PGX_GCP_DEBUG_DELAY ) pgx_delay_msec( PGX_GCP_DEBUG_DELAY_TIME1 );
			pgx_gcp_crc( buffer_to_tx, 3 );
												if( PGX_GCP_DEBUG_DELAY ) pgx_delay_msec( PGX_GCP_DEBUG_DELAY_TIME1 );
			pgx_gcp_engage_end( );
			
			pgx_delay_sec( 2 );
			pgx_gcp_reset( );
		}
	}										
	PGX_HALT;
}

*/










































// 	while( 1 ) {
//		while( !DataRdyUSART() ); 	//DataRdyUSART ret 1 if data is present
//		pgx_lcd_hd44780_put_char( 0 , ReadUSART() );
//	}

	//strcpypgm2ram( pgx_gcp_buffer_rx_01, "hallo\0" );

	//pgx_lcd_hd44780_put_char( 0 , (pgx_gcp_rx() - 77)  );
	//pgx_gcp_rx( );
	//pgx_lcd_hd44780_write_p_string		( _pgx_Uint8 ControllerNumber , _pgx_Uint8 Ln , _pgx_Uint8 Pos , _pgx_int8 * Str );
	//pgx_lcd_hd44780_write_p_string( 0 , 0 , 5 , pgx_gcp_buffer_rx_01 );
	//pgx_gcp_rx();
	//pgx_gcp_reset( );





		//get = pgx_gcp_rx_data_ready( );
		//if( get != PGX_GCP_RX_DATA_READY_NONE ) {
			//pgx_lcd_hd44780_write_p_string( 0 , 1 , 0 , pgx_gcp_v_config[ get ].xbuffer_ptr );
			//stampa bene quella in engage end
			//pgx_delay_sec( 1 );
			//pgx_lcd_hd44780_clear( 0 );
			//pgx_lcd_hd44780_put_char( 0 , '_' );
			//pgx_lcd_hd44780_put_char( 0 , get + 48 ); 
			//pgx_lcd_hd44780_put_char( 0 , '_' );
			//pgx_lcd_hd44780_put_char( 0 , pgx_gcp_nconfig + 48 );
			//pgx_lcd_hd44780_put_char( 0 , (_pgx_Uint8)pgx_gcp_bindex + 48 );	
			//pgx_gcp_rx_data_read( get );  //=1
			//pgx_lcd_hd44780_put_char( 0 , ' ' );
			//pgx_lcd_hd44780_put_char( 0 , pgx_gcp_v_config[ 0 ].xbuffer_ptr[ 0 ] );
			//pgx_lcd_hd44780_put_char( 0 , pgx_gcp_v_config[ 0 ].xbuffer_ptr[ 1 ] );
			//pgx_lcd_hd44780_put_char( 0 , pgx_gcp_v_config[ 1 ].xbuffer_ptr[ 0 ] );
			//pgx_lcd_hd44780_put_char( 0 , pgx_gcp_v_config[ 1 ].xbuffer_ptr[ 1 ] );
			//pgx_delay_sec( 1 );
			//pgx_lcd_hd44780_write_string( 0 , pgx_gcp_v_config[ get ].xbuffer_ptr ); sbaglia!
		//}
		
		//if( pgx_gcp_v_config[ 1 ].xbuffer_status == PGX_GCP_BUFFER_FULL ) {
//		if( pgx_gcp_v_config[ 1 ].xbuffer_status > 169 ) {
//			break;
//		}
	//pgx_gcp_buffer_rx_01[7]='\0';
	//pgx_lcd_hd44780_write_p_string( 0 , 1 , 0 , pgx_gcp_buffer_rx_01 );
 
 
 /*
	primo tentativo con version inglobata
 	//#######################################################################
	//		E N G A G E
	//#######################################################################
	//---[ TX - Engage Control ]---
	_pgx_Uint8 pgx_gcp_engage( void ) {	
		//--------------------------------------------------------------------------
		if( pgx_gcp_flag_engage == PGX_NO ) {
			if( pgx_gcp_tx_control_byte( PGX_GCP_CONTROL_ENGAGE ) == PGX_OK ) {
			//if( pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_ENGAGE ) == PGX_OK ) {
				//---[ Version Check ]---
				//if( pgx_gcp_tx_version() == PGX_OK ) {
					if( pgx_gcp_read_byte_serial( PGX_GCP_TIMEOUT_MS_DIAL ) == PGX_OK ) {
						if( pgx_gcp_dbyte == PGX_GCP_CONTROL_ENGAGE_REPLY )
						pgx_gcp_flag_engage = PGX_YES;
						pgx_gcp_flag_tx = PGX_YES;
						#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_ENGAGE_ENABLE == PGX_ENABLE ) )
							PGX_GCP_LED_ENGAGE_LAT = PGX_ON;
						#endif
						#if PGX_ERROR_IS_ENABLE
							pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
						#endif
						return( PGX_OK );
					}
				//}
			}
   			// #if ( PGX_GCP_AUTORESET_ENGAGE_ENABLE == PGX_ENABLE )
				// if( pgx_gcp_reset() == PGX_OK ) {
					// #if PGX_ERROR_IS_ENABLE
						// pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_ENGAGE_RESETTED , PGX_ERROR_WARNING );
					// #endif
					// return( PGX_OK );
				// }
			// #endif 
		}
		#if PGX_ERROR_IS_ENABLE
			pgx_error_set( PGX_ERROR_GCP , PGX_GCP_ERROR_ENGAGE_FAILED , PGX_ERROR_ERROR );
		#endif
		return( PGX_NOK );
	}
	
	//---[ RX - Engage ]---
	_pgx_Uint8 pgx_gcp_rx_engage( void ) {
		//--------------------------------------------------------------------------
		#if ( ( PGX_GCP_LED_GLOBAL_ENABLE == PGX_ENABLE ) && ( PGX_GCP_LED_ENGAGE_ENABLE == PGX_ENABLE ) )
			PGX_GCP_LED_ENGAGE_LAT = PGX_ON;
		#endif
		#if ( ( PGX_GCP_DEBUG_GLOBAL == PGX_ENABLE ) && ( PGX_GCP_DEBUG_ENGAGE_REPLY == PGX_ENABLE ) )
		#endif
		//---[ Version Check ]---
		//if( pgx_gcp_rx_version() == PGX_OK ) {
			pgx_gcp_send_byte_serial( PGX_GCP_CONTROL_ENGAGE_REPLY );
			pgx_gcp_flag_engage = PGX_YES;
			pgx_gcp_flag_tx = PGX_NO;
			#if PGX_ERROR_IS_ENABLE
				pgx_error_set( PGX_ERROR_GCP , PGX_OK , PGX_ERROR_OK );
			#endif
			return( PGX_OK );
		//}
		//return( PGX_NOK );
	}
	
*/
	
/*
sost. 	PGX_GCP_CRC_OK 			con pg-ok, ma solo mentre sta funzionando
		PGX_GCP_CONFIG_OK,
		PGX_GCP_COMMAND_OK,
		PGX_GCP_STATUS_MOD_OK,
			
rename all f() nella forma:
	pgx_gcp_tx_crc
	pgx_gcp_rx_crc
		
/* 

considerare clear_buffer quando non c'e' risposta e si accumulano nel buffer

	_pgx_Uin8	pgx_gcp_flag_reg;
	
	pgx_gcp_flag_reg = 0; 
	
	//---[ Flag ]---
	#define		PGX_GCP_FLAG_SET_TX				0b00000001
	#define		PGX_GCP_FLAG_SET_ENGAGE			0b00000010
	#define		PGX_GCP_FLAG_SET_DATA_MODE		0b00000100
	#define		PGX_GCP_FLAG_SET_REQUEST			0b00001000
	#define		PGX_GCP_FLAG_SET_STREAMING		0b00010000
	#define		PGX_GCP_FLAG_SET_5				0b00100000
	#define		PGX_GCP_FLAG_SET_6				0b01000000
	#define		PGX_GCP_FLAG_SET_7				0b10000000
 	
	// #define		PGX_GCP_FLAG_CLEAR_TX			0b11111110
	// #define		PGX_GCP_FLAG_CLEAR_ENGAGE		0b11111101
	// #define		PGX_GCP_FLAG_CLEAR_DATA_MODE		0b11111011
	// #define		PGX_GCP_FLAG_CLEAR_REQUEST		0b11110111
	// #define		PGX_GCP_FLAG_CLEAR_STREAMING		0b11101111
	// #define		PGX_GCP_FLAG_CLEAR_5				0b11011111
	// #define		PGX_GCP_FLAG_CLEAR_6				0b10111111
	// #define		PGX_GCP_FLAG_CLEAR_7				0b01111111 
	
	//complemento a 1 della maschera, cancellare l'altra
	void	pgx_gcp_flag_set( _pgx_Uin8 flag , _pgx_Uin8 value ) {
		//--------------------------------------------------------------------------
		if( value )
			pgx_gcp_flag_reg |= flag;
		else
			pgx_gcp_flag_reg &= flag;
		
	}
	
	void	pgx_gcp_flag_get( _pgx_Uin8 flag , _pgx_Uin8 val ) {
		//--------------------------------------------------------------------------
		
	}

	

	 		// //---[ Flag ]---
	// _pgx_Uint8	pgx_gcp_flag_tx;							//(1 bit flag todo)	E' il master, chi invia control.
	// _pgx_Uint8	pgx_gcp_flag_engage;						//(1 bit flag todo)
	// _pgx_Uint8	pgx_gcp_flag_data_mode;					//(1 bit flag todo)
	// _pgx_Uint8	pgx_gcp_flag_request;					//(1 bit flag todo)
	// _pgx_Uint8	pgx_gcp_flag_streaming;					//(1 bit flag todo)
	// //_pgx_Uint8	pgx_gcp_flag_version;					//(1 bit flag todo) 
	 */