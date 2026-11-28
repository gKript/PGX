//GCP - General Communication Protocol

#ifndef _PGIMX_GCP_H_
	#define _PGIMX_GCP_H_

	#if ( PGIMX_GCP == PGX_ENABLE )

 		//---[ Version ]---
		#define	PGX_GCP_VERSION_MAJOR							0
		#define	PGX_GCP_VERSION_MINOR							1
		//---[ End Version ]---
	
		//---[ Debug ]---
		#define	PGX_GCP_DEBUG_GLOBAL								PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		//---
		#define	PGX_GCP_DEBUG_ESCAPE								PGX_DISABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_ESCAPE_REPLY						PGX_DISABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_ENGAGE								PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_ENGAGE_REPLY						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_ENGAGE_END							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_ENGAGE_END_REPLY					PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_DATA								PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_DATA_REPLY							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_DATA_END							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_DATA_END_REPLY						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_CRC								PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_CRC_REPLY							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_CRC_OK								PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_CRC_BYTE							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_CRC_FAILED							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_REQUEST							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_STREAMING							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_STREAMING_REPLY					PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_VERSION							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_VERSION_REPLY						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_CONFIG								PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_CONFIG_REPLY						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_CONFIG_OK							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_CONFIG_NUMBER						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_CONFIG_NUMBER_REPLY				PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_STATUS_SYNC						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_STATUS_SYNC_REPLY					PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_STATUS_MOD							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_STATUS_MOD_REPLY					PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_RESET								PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_RESET_REPLY						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_RESET_CLEAR_LCD					PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_STATUS_VALUE						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_WAITING_DATA						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define	PGX_GCP_DEBUG_TX_BUFFER							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		//---
		#define PGX_GCP_DEBUG_CHAR_ASCII_OFFSET					48
		//---[ End Debug ]---
		
		//---[ Buffer Status ]---
		#define	PGX_GCP_BUFFER_EMPTY								'e'
		#define	PGX_GCP_BUFFER_INCOMPLETE						'i'
		#define	PGX_GCP_BUFFER_FULL								'f'
		#define	PGX_GCP_BUFFER_CRC								'c'
//		#define	PGX_GCP_BUFFER_DECRYPTED							'd'
		#define	PGX_GCP_BUFFER_READ								'r'
		#define	PGX_GCP_BUFFER_UNKNOWN							'?'
		//---[ End Buffer Status ]---
		
		//---[ Buffer Rx Default ]---
		#define PGX_GCP_BUFFER_RX_DEFAULT_LENGTH					1		//!< Only 1 byte at time>
		//---[ End Buffer Rx Default ]---		
		
		//---[ Config Number ]---
		#define	PGX_GCP_CONFIG_00								0
		#define	PGX_GCP_CONFIG_01								1
		#define	PGX_GCP_CONFIG_02								2
		#define	PGX_GCP_CONFIG_03								3
		#define	PGX_GCP_CONFIG_04								4
		#define	PGX_GCP_CONFIG_05								5
		#define	PGX_GCP_CONFIG_06								6
		#define	PGX_GCP_CONFIG_07								7
		#define	PGX_GCP_CONFIG_08								8
		#define	PGX_GCP_CONFIG_09								9
		#define	PGX_GCP_CONFIG_10								10
		#define	PGX_GCP_CONFIG_11								11
		#define	PGX_GCP_CONFIG_12								12
		#define	PGX_GCP_CONFIG_13								13
		#define	PGX_GCP_CONFIG_14								14
		#define	PGX_GCP_CONFIG_15								15
		#define	PGX_GCP_CONFIG_16								16
		//---[ End Config Number ]---
		
		//---[ CRC Flag]---
		#define	PGX_GCP_CRC_OFF									0
		#define	PGX_GCP_CRC_ON									1
		//---[ End CRC Flag ]---

		// //---[ Flag ]---
		// #define	PGX_GCP_FLAG_SET_TX								0b00000001
		// #define	PGX_GCP_FLAG_SET_ENGAGE							0b00000010
		// #define	PGX_GCP_FLAG_SET_DATA_MODE						0b00000100
		// #define	PGX_GCP_FLAG_SET_REQUEST							0b00001000
		// #define	PGX_GCP_FLAG_SET_STREAMING						0b00010000
		// #define	PGX_GCP_FLAG_SET_CRYPT							0b00100000
	// //	#define	PGX_GCP_FLAG_SET_6								0b01000000
	// //	#define	PGX_GCP_FLAG_SET_7								0b10000000
		// //---[ And Flag ]---
		
		//---[ Buffer Mode ]---
		#define	PGX_GCP_BUFFER									0
		#define	PGX_GCP_STRING									1
		//---[ End Buffer Mode ]---

		//---[ Offset Reply Byte ]---
		#define	PGX_GCP_REPLY_OFFSET_ADD							32		//!< Must match "Control Byte" below defined.
		//---[ End Offset Reply Byte ]---
		
		//---[ Identifier Control Byte ]---
		#define	PGX_GCP_CONTROL_ESCAPE							'>'		//!< Escape char>
		#define	PGX_GCP_CONTROL_ESCAPE_REPLY						'^'		//!< Escape char reply>
		//---[ End Identifier Control Byte ]---
		
/* 		//---[ Identifier Command Byte ]---
		#define	PGX_GCP_CONTROL_ESCAPE							'?'		//!< Escape char>
		#define	PGX_GCP_CONTROL_ESCAPE_REPLY						'_'		//!< Escape char reply>
		//---[ End Identifier Command Byte ]--- */

		//---[ Control Byte ]---
		#define	PGX_GCP_CONTROL_ENGAGE							'E'	
		#define	PGX_GCP_CONTROL_ENGAGE_REPLY						'e'		//!< PGX_GCP_CONTROL_ENGAGE_REPLY = PGX_GCP_CONTROL_ENGAGE + PGX_GCP_REPLY_OFFSET_ADD>
		//---
		#define PGX_GCP_CONTROL_VERSION							'V'
		#define PGX_GCP_CONTROL_VERSION_REPLY					'v'
		//---
		#define PGX_GCP_CONTROL_CONFIG							'C'
		#define PGX_GCP_CONTROL_CONFIG_REPLY						'c'
		//---
		#define PGX_GCP_CONTROL_DATA								'D'
		#define PGX_GCP_CONTROL_DATA_REPLY						'd'
		//---
		#define PGX_GCP_CONTROL_DATA_END							'Z'
		#define PGX_GCP_CONTROL_DATA_END_REPLY					'z'
		//---
		#define PGX_GCP_CONTROL_STATUS_SYNC						'S'
		#define PGX_GCP_CONTROL_STATUS_SYNC_REPLY				's'
		//---
		#define PGX_GCP_CONTROL_STATUS_MOD						'M'
		#define PGX_GCP_CONTROL_STATUS_MOD_REPLY					'm'
		//---
		#define PGX_GCP_CONTROL_CRC								'K'
		#define PGX_GCP_CONTROL_CRC_REPLY						'k'
		//---
		#define PGX_GCP_CONTROL_ENGAGE_END						'X'
		#define PGX_GCP_CONTROL_ENGAGE_END_REPLY					'x'
		//---
		#define PGX_GCP_CONTROL_RESET							'R'
		#define PGX_GCP_CONTROL_RESET_REPLY						'r'
		//---
		#define PGX_GCP_CONTROL_REQUEST							'Q'
		#define PGX_GCP_CONTROL_REQUEST_REPLY					'q'
		//---
		#define PGX_GCP_CONTROL_STREAMING						'G'
		#define PGX_GCP_CONTROL_STREAMING_REPLY					'g'
		//---
		#define PGX_GCP_CONTROL_COMMAND							'A'
		#define PGX_GCP_CONTROL_COMMAND_REPLY					'a'
		//---[ End Control Byte ]---
		
		//---[ Return Messages ]---			
		#define	PGX_GCP_RX_DATA_READY_NO							0xFF	//must be > #config					

		enum _pgx_gcp_return_code_enum {
			PGX_GCP_DUMMY = 100,
			PGX_GCP_WAITING_DATA,
			// PGX_GCP_CRC_OK,
			// PGX_GCP_CONFIG_OK,
			// PGX_GCP_COMMAND_OK,
			// PGX_GCP_STATUS_MOD_OK,
			PGX_GCP_STATUS_WAITING,
			PGX_GCP_STREAMING_ON,
			PGX_GCP_STREAMING_OFF,
			PGX_GCP_ERROR_CONTROLBYTE_RESETTED,
			PGX_GCP_ERROR_CONTROLBYTE_RESET_FAIL,
			PGX_GCP_ERROR_ENGAGE_FAILED,
			PGX_GCP_ERROR_ENGAGE_END_FAILED,
			PGX_GCP_ERROR_ENGAGE_RESETTED,
			PGX_GCP_ERROR_ENGAGE_NO,
			PGX_GCP_ERROR_DATA_FAILED,
			PGX_GCP_ERROR_DATA_END_FAILED,
			PGX_GCP_ERROR_CONFIG_FAILED,
			PGX_GCP_ERROR_STATUS_SYNC_FAILED,
			PGX_GCP_ERROR_STATUS_MOD_FAILED,
			PGX_GCP_ERROR_REQUEST_FAILED,
			PGX_GCP_ERROR_STREAMING_FAILED,
			PGX_GCP_ERROR_RESET_FAILED,
			PGX_GCP_ERROR_COMMAND_FAILED,
			PGX_GCP_ERROR_SAVE_BYTE_BUFFER_FAILED,
			PGX_GCP_ERROR_READ_BYTE_SERIAL_TIMEOUT,
			PGX_GCP_ERROR_TX_CONTROL_FAILED,
			PGX_GCP_ERROR_CRC_FAILED,
			PGX_GCP_ERROR_CRC_TX_FAILED,
			PGX_GCP_ERROR_CRC_COMPARE_FAILED,
			PGX_GCP_ERROR_CRC32_CANNOT_MATH,
			PGX_GCP_ERROR_TX_BUFFER_FAILED,
			PGX_GCP_ERROR_TX_STRING_FAILED,
			PGX_GCP_ERROR_RX_DATA_READY_NO,
			PGX_GCP_ERROR_RX_CONTROL_TIMEOUT,
			PGX_GCP_ERROR_RX_BYTE_TIMEOUT,
			PGX_GCP_ERROR_RX_CONFIG_FAILED,
			PGX_GCP_ERROR_RX_REQUEST_FAILED,
			PGX_GCP_ERROR_RX_STATUS_FAILED,
			PGX_GCP_ERROR_RX_MOD_STATUS_FAILED,
			PGX_GCP_ERROR_RX_CRC_TIMEOUT,
			PGX_GCP_ERROR_RX_CRC_COMPARE_FAILED,
			PGX_GCP_ERROR_RX_COMMAND_FAILED,
			
			PGX_GCP_ERROR_VERSION_FAILED,
			PGX_GCP_ERROR_VERSION_WRONG_APPLICATION_NAME,
			PGX_GCP_ERROR_VERSION_WRONG_PICGIM_MINOR,
			PGX_GCP_ERROR_VERSION_WRONG_PICGIM_MAJOR,
			PGX_GCP_ERROR_VERSION_WRONG_APPLICATION_MINOR,
			PGX_GCP_ERROR_VERSION_WRONG_APPLICATION_MAIOR
		};
		//---[ END Return Message ]---
				
		//---[ Prototype ]---
		extern _pgx_Uint8	pgx_gcp_dbyte;							//!< Generic rx byte>
		extern _pgx_Uint8	pgx_gcp_nconfig;							//!< Config id number>
		extern _pgx_Uint16	pgx_gcp_bindex;							//!< variabile di supporto alla modifica dell'indice del buffer
		
		extern _pgx_Uint8	pgx_gcp_rdr_index;
		extern _pgx_Uint8	pgx_gcp_rdu_index;
		extern _pgx_Uint8	pgx_gcp_rde_index;
		
		extern _pgx_Uint8	pgx_gcp_flag_tx;							//!<(1 bit flag todo?)
		extern _pgx_Uint8	pgx_gcp_flag_engage;						//!<(1 bit flag todo?)
		//extern _pgx_Uint8	pgx_gcp_flag_version;					//!<(1 bit flag todo?)
		extern _pgx_Uint8	pgx_gcp_flag_data_mode;					//!<(1 bit flag todo?)
		extern _pgx_Uint8	pgx_gcp_flag_request;					//!<(1 bit flag todo?)
		extern _pgx_Uint8	pgx_gcp_flag_streaming;					//!<(1 bit flag todo?)
		
		#if ( PGX_GCP_CRC_ENABLE == PGX_ENABLE )
			extern _pgx_Uint32_VAL	pgx_gcp_crc32_local;				//variabile di supporto al calcolo e contenimento della crc del buffer
			extern _pgx_Uint32_VAL	pgx_gcp_crc32_remote;			//variabile di supporto al calcolo e contenimento della crc del buffer
		#endif	

		extern _pgx_Uint8	pgx_gcp_buffer_rx_default[ PGX_GCP_BUFFER_RX_DEFAULT_LENGTH ];	//!< Rx user buffer (config 00) - DEFAULT
		#if ( PGX_GCP_BUFFER_RX_01_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_01[ PGX_GCP_BUFFER_RX_01_LENGTH ];			//!< Rx user buffer (config 01)
		#endif
		#if ( PGX_GCP_BUFFER_RX_02_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_02[ PGX_GCP_BUFFER_RX_02_LENGTH ];			//!< Rx user buffer (config 02)
		#endif
		#if ( PGX_GCP_BUFFER_RX_03_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_03[ PGX_GCP_BUFFER_RX_03_LENGTH ];			//!< Rx user buffer (config 03)
		#endif
		#if ( PGX_GCP_BUFFER_RX_04_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_04[ PGX_GCP_BUFFER_RX_04_LENGTH ];			//!< Rx user buffer (config 04)
		#endif
		#if ( PGX_GCP_BUFFER_RX_05_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_05[ PGX_GCP_BUFFER_RX_05_LENGTH ];			//!< Rx user buffer (config 05)
		#endif
		#if ( PGX_GCP_BUFFER_RX_06_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_06[ PGX_GCP_BUFFER_RX_06_LENGTH ];			//!< Rx user buffer (config 06)
		#endif
		#if ( PGX_GCP_BUFFER_RX_07_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_07[ PGX_GCP_BUFFER_RX_07_LENGTH ];			//!< Rx user buffer (config 07)
		#endif
		#if ( PGX_GCP_BUFFER_RX_08_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_08[ PGX_GCP_BUFFER_RX_08_LENGTH ];			//!< Rx user buffer (config 08)
		#endif
		#if ( PGX_GCP_BUFFER_RX_09_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_09[ PGX_GCP_BUFFER_RX_09_LENGTH ];			//!< Rx user buffer (config 09)
		#endif
		#if ( PGX_GCP_BUFFER_RX_10_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_10[ PGX_GCP_BUFFER_RX_10_LENGTH ];			//!< Rx user buffer (config 10)
		#endif
		#if ( PGX_GCP_BUFFER_RX_11_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_11[ PGX_GCP_BUFFER_RX_11_LENGTH ];			//!< Rx user buffer (config 11)
		#endif
		#if ( PGX_GCP_BUFFER_RX_12_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_12[ PGX_GCP_BUFFER_RX_12_LENGTH ];			//!< Rx user buffer (config 12)
		#endif
		#if ( PGX_GCP_BUFFER_RX_13_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_13[ PGX_GCP_BUFFER_RX_13_LENGTH ];			//!< Rx user buffer (config 13)
		#endif
		#if ( PGX_GCP_BUFFER_RX_14_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_14[ PGX_GCP_BUFFER_RX_14_LENGTH ];			//!< Rx user buffer (config 14)
		#endif
		#if ( PGX_GCP_BUFFER_RX_15_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_15[ PGX_GCP_BUFFER_RX_15_LENGTH ];			//!< Rx user buffer (config 15)
		#endif
		#if ( PGX_GCP_BUFFER_RX_16_ENABLE == PGX_ENABLE )
			extern _pgx_Uint8	pgx_gcp_buffer_rx_16[ PGX_GCP_BUFFER_RX_16_LENGTH ];			//!< Rx user buffer (config 16)
		#endif
		
				//!< Structures of the GCP session (one definition, used by pgx_gcp.c; layout as in the implementation).
		struct pgx_gcp_str_version {
			_pgx_Uint8	user_app_name[ 4 ];					//!< Exactly 4 bytes, no terminator. User's application name as identifier
			_pgx_Uint8	user_app_version_major;				//!< #1Byte. User's application major version.
			_pgx_Uint8	user_app_version_minor;				//!< #1Byte. User's application minor version.
			_pgx_Uint8	pgx_version_major;				//!< #1Byte. PicGIMX major version.
			_pgx_Uint8	pgx_version_minor;				//!< #1Byte. PicGIMX minor version.
		};

		struct	pgx_gcp_str_config {
			void		* xbuffer_ptr;						//!< Payload buffer pointer
			_pgx_Uint8	xbuffer_mode;						//!< Type of use: PGX_GCP_BUFFER or PGX_GCP_STRING
			_pgx_Uint16	xbuffer_length;						//!< Payload length; 0 = stream
			_pgx_Uint16	xbuffer_index;						//!< Current position in the buffer
			#if ( ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE ) || ( PGX_GCP_STATUS_MOD_ENABLE ==  PGX_ENABLE ) )
				_pgx_Uint8	xbuffer_status;					//!< PGX_GCP_BUFFER_EMPTY, PGX_GCP_BUFFER_INCOMPLETE, PGX_GCP_BUFFER_FULL
			#endif
		};

		struct	pgx_gcp_str_udata {
			_pgx_Uint8	uconf;	//!< #configuration
			void *		uptr;	//!< buffer-ptr
			_pgx_Uint16	ulen;	//!< #byte rx
		};

		extern	struct pgx_gcp_str_version	pgx_gcp_version;
		extern	struct pgx_gcp_str_config	pgx_gcp_v_config[ ( PGX_GCP_CONFIGS_NUMBER + 1 ) ];
		extern	struct pgx_gcp_str_udata		pgx_gcp_udata;
		
		//#######################################################################
		//---[   C O M M A N D   ]---
		//#######################################################################
		
		/*!
			\brief			Control to initialize all protocol variables and set hardware.\n
							Must be run by the first.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.

		*/
		void		pgx_gcp_init								( void );

		/*!
			\brief			Control to execute local reset function to remote host and then locally.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/		 
		_pgx_Uint8	pgx_gcp_reset							( void );	

		/*!
			\brief			Control to reset all variables locally.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		void 		pgx_gcp_reset_local						( void );		

		/*!
			\brief			Control to occupy hardware channel and have the right to transmit.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_engage							( void );

		/*!
			\brief			Control to release hardware channel.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_engage_end						( void );

		#if ( PGX_GCP_REQUEST_ENABLE == PGX_ENABLE )
			
			/*!
				\brief			Control to set transmission request flag. \n
								Conditions.
				\attention		Nothing.
				\return 		Nothing.
				\param			Nothing.
			*/
			void		pgx_gcp_request_set					( _pgx_Uint8 qvalue );
					
			/*!
				\brief			Control sent from receiving host, requiring to transmitter.\n
								Conditions.
				\attention		Nothing.
				\return 		Nothing.
				\param			Nothing.
			*/
			_pgx_Uint8	pgx_gcp_request						( void );

			/*!
				\brief			What it do. \n
								Conditions.
				\attention		Nothing.
				\return 		Nothing.
				\param			Nothing.
			*/
			_pgx_Uint8	pgx_gcp_rx_request					( void );
		#endif

		/*!
			\brief			Control to change configuration. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_config							( _pgx_Uint8 configuration );	

		/*!
			\brief			Control to enter in data mode. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_data								( void );	

		/*!
			\brief			Control to exit data mode.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_data_end							( void ); 

		/*!
			\brief			Control to exit data mode.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/		
		_pgx_Uint8	pgx_gcp_tx_version						( void );
		
		/*!
			\brief			Control to exit data mode.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/		
		_pgx_Uint8	pgx_gcp_rx_version						( void );
	
		#if ( PGX_GCP_STATUS_SYNC_ENABLE ==  PGX_ENABLE )
			/*!
				\brief			Control to syncronize and retrieve remote status to local one.\n
								Conditions.
				\attention		Nothing.
				\return 		Nothing.
				\param			Nothing.
			*/
			_pgx_Uint8	pgx_gcp_status_sync					( void );
		#endif
		
		#if ( PGX_GCP_STATUS_MOD_ENABLE == PGX_ENABLE )
			/*!
				\brief			Control to overwrite remote status. It is usefull with short string transmission, because void need to send full buffer, allowing to set buffer to full without complete transmission of buffer containing string.\n
								Conditions.
				\attention		Nothing.
				\return 		Nothing.
				\param			Nothing.
			*/
			_pgx_Uint8 		pgx_gcp_status_mod				( _pgx_Uint8 value );
		#endif
		
		//#######################################################################
		//---[   F U N C T I O N   ]---
		//#######################################################################

		/*!
			\brief			Control to send a byte.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_tx_control_byte					( _pgx_Uint8 control );

		/*!
			\brief			Control to transmit a buffer.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_tx_buffer						( _pgx_Uint8 * tbuffer );


		/*!
			\brief			Control to transmit a null terminated string.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_tx_string						( _pgx_Uint8 * tstring );

		/*!
			\brief			Receiving routine. Inserted within a loop of the user code allows dialogue with the transmitting part.//BLOCKING or NOT BLOCKING\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx								( void );

		/*!
			\brief			This function checks for incoming data.\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_data_ready					( void );

		/*!
			\brief			This function must be used to read data from buffer, because manages parameters and status. //BLOCKING or NOT BLOCKING\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	*	pgx_gcp_rx_data_read					( void );

		/*!
???			\brief			What it do. //BLOCKING or NOT BLOCKING\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_send_byte_serial					( _pgx_Uint8 sbyte );		

		/*!
			\brief			What it do. //cicla, o arriva il dato, o quando a zero esce con errore //BLOCKING or NOT BLOCKING\n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_read_byte_serial					( _pgx_Uint16 tdelay );

		/*!
			\brief			What it do. \n   ////Scrive con parametri idella config attuale; setta il full se scrive l'ultimo byte del buffer ed al successivo byte ricomincia da index=0 e setta l'INCOMPLETE
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_save_byte_buffer					( void );
		
		#if ( PGX_GCP_CRC_ENABLE == PGX_ENABLE )
			/*!
				\brief			What it do. \n
								Conditions.
				\attention		Nothing.
				\return 		Nothing.
				\param			Nothing.
			*/
			_pgx_Uint8	pgx_gcp_crc						( _pgx_Uint8 * cbuffer, _pgx_Uint16 cbuffer_length );

			/*!
				\brief			What it do. //write directly in pgx_gcp_crc32_local\n
								Conditions.
				\attention		Nothing.
				\return 		Nothing.
				\param			Nothing.
			*/
			_pgx_Uint8	pgx_gcp_crc32_calc				( _pgx_Uint8 * cbuffer, _pgx_Uint16 cbuffer_length );//( _pgx_Uint8 * cbuffer );
			/*!
				\brief			What it do. \n
								Conditions.
				\attention		Nothing.
				\return 		Nothing.
				\param			Nothing.
			*/
			_pgx_Uint8	pgx_gcp_rx_crc					( void );
		#endif
		
		//#######################################################################
		//---[   R X   ]---
		//#######################################################################
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_reset							( void );
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_engage						( void );
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_config						( void );		
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_escape						( void );
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_data_end						( void );
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_data							( void );
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_engage_end					( void );
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_status_sync					( void );
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_status_mod					( void );

		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		_pgx_Uint8	pgx_gcp_rx_command						( void );
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.						//config:	PGX_GCP_CONFIG_00... PGX_GCP_CONFIG_16
		*/													//crc_flag: PGX_GCP_CRC_ON | PGX_GCP_CRC_OFF
		_pgx_Uint8	pgx_gcp_send								( void * buffer_pointer, _pgx_Uint8 config, _pgx_Uint8 crc_flag ); // U S E R   F U N C T I O N
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		//_pgx_Uint8 *	pgx_gcp_read								( void ); // U S E R   F U N C T I O N
		_pgx_Uint8	pgx_gcp_read								( void ); // U S E R   F U N C T I O N
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		void	pgx_gcp_rx_set_empty							( void );
		
		/*!
			\brief			What it do. \n
							Conditions.
			\attention		Nothing.
			\return 		Nothing.
			\param			Nothing.
		*/
		void	pgx_gcp_empty_serial							( void );
	
		//---[ End Prototype ]---
 	#endif
#endif /* _PGIMX_GCP_H_ */
 
 
/* 
	void		pgx_gcp_init								( void );	 
	_pgx_Uint8	pgx_gcp_reset							( void );	
	void 		pgx_gcp_reset_local						( void );	
	_pgx_Uint8	pgx_gcp_engage							( void );
	_pgx_Uint8	pgx_gcp_engage_end						( void );
	_pgx_Uint8	pgx_gcp_data								( void );	
	_pgx_Uint8	pgx_gcp_data_end							( void );
	_pgx_Uint8	pgx_gcp_config							( _pgx_Uint8 configuration );	
	_pgx_Uint8	pgx_gcp_status_sync						( void );
	_pgx_Uint8 	pgx_gcp_status_mod						( _pgx_Uint8 value );
	void		pgx_gcp_request_set						( _pgx_Uint8 qvalue );
	_pgx_Uint8	pgx_gcp_crc								( _pgx_Uint8 * cbuffer, _pgx_Uint16 cbuffer_length );
	_pgx_Uint8	pgx_gcp_crc32_calc						( _pgx_Uint8 * cbuffer, _pgx_Uint16 cbuffer_length );//( _pgx_Uint8 * cbuffer );
	_pgx_Uint8	pgx_gcp_tx_version						( void );
	_pgx_Uint8	pgx_gcp_rx_version						( void );
	_pgx_Uint8	pgx_gcp_tx_control_byte					( _pgx_Uint8 control );
	_pgx_Uint8	pgx_gcp_tx_buffer						( _pgx_Uint8 * tbuffer );
	_pgx_Uint8	pgx_gcp_tx_string						( _pgx_Uint8 * tstring );
	_pgx_Uint8	pgx_gcp_rx								( void );
	_pgx_Uint8	pgx_gcp_rx_data_ready					( void );
	_pgx_Uint8 * pgx_gcp_rx_data_read						( void );
	_pgx_Uint8	pgx_gcp_send_byte_serial					( _pgx_Uint8 sbyte );		
	_pgx_Uint8	pgx_gcp_read_byte_serial					( _pgx_Uint16 tdelay );
	_pgx_Uint8	pgx_gcp_save_byte_buffer					( void );
	_pgx_Uint8	pgx_gcp_rx_crc							( void );
	_pgx_Uint8	pgx_gcp_rx_reset							( void );
	_pgx_Uint8	pgx_gcp_rx_engage						( void );
	_pgx_Uint8	pgx_gcp_rx_config						( void );		
	_pgx_Uint8	pgx_gcp_rx_request						( void );
	_pgx_Uint8	pgx_gcp_rx_escape						( void );
	_pgx_Uint8	pgx_gcp_rx_data_end						( void );
	_pgx_Uint8	pgx_gcp_rx_data							( void );
	_pgx_Uint8	pgx_gcp_rx_engage_end					( void );
	_pgx_Uint8	pgx_gcp_rx_status_sync					( void );
	_pgx_Uint8	pgx_gcp_rx_status_mod					( void );
	_pgx_Uint8	pgx_gcp_rx_command						( void );
	_pgx_Uint8	pgx_gcp_send								( void * buffer_pointer, _pgx_Uint8 config, _pgx_Uint8 crc_flag ); // U S E R   F U N C T I O N
	_pgx_Uint8 *	pgx_gcp_read								( void ); // U S E R   F U N C T I O N
	void		pgx_gcp_rx_set_empty						( void );
	void		pgx_gcp_empty_serial						( void );
*/


		// /*!
			// \brief			What it do. \n
							// Conditions.
			// \attention		Nothing.
			// \return 		Nothing.
			// \param			Nothing.
		// // #define	PGX_GCP_FLAG_SET_TX								0b00000001
		// // #define	PGX_GCP_FLAG_SET_ENGAGE							0b00000010
		// // #define	PGX_GCP_FLAG_SET_DATA_MODE						0b00000100
		// // #define	PGX_GCP_FLAG_SET_REQUEST							0b00001000
		// // #define	PGX_GCP_FLAG_SET_STREAMING						0b00010000
		// // #define	PGX_GCP_FLAG_SET_CRYPT							0b00100000
		
		// //	value: PGX_ON | PGX_OFF
		
		// */		
		// void	pgx_gcp_flag_set( _pgx_Uin8 flag , _pgx_Uin8 value );
		
		// /*!
			// \brief			What it do. \n
							// Conditions.	
			// \attention		Nothing.
			// \return 		Nothing.
			// \param			Nothing.
		// */
		// _pgx_Uin8	pgx_gcp_flag_get( _pgx_Uin8 flag );
		
		