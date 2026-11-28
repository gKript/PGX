//GCP - General Communication Protocol

#ifndef _PGIMX_GCP_SETUP_PUBLIC_H_
	#define _PGIMX_GCP_SETUP_PUBLIC_H_

	#if ( PGIMX_GCP == PGX_ENABLE )

		//-------------------------------------------------------------------------------------------------------------
		//		A P P L I C A T I O N
		//-------------------------------------------------------------------------------------------------------------
		#define	PGX_GCP_APPLICATION_NAME							"USER"		//!< Must be length #4 Byte. User's application name as identifier.
		#define	PGX_GCP_APPLICATION_VERSION_MAJOR				0			//!< #1Byte (Min. 0 - Max. 255 )
		#define	PGX_GCP_APPLICATION_VERSION_MINOR				1			//!< #1Byte	(Min. 0 - Max. 255 )
		
		//-------------------------------------------------------------------------------------------------------------
		//		V E R S I O N   -   C H E C K
		//-------------------------------------------------------------------------------------------------------------
		#define	PGX_GCP_VERSION_CHECK_ENABLE						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		
		//-------------------------------------------------------------------------------------------------------------
		//		D E L A Y
		//-------------------------------------------------------------------------------------------------------------
		#define	PGX_GCP_DELAY_RESET_TX							1000		//!< Min. 1ms - Max. 60000ms	//t-TX > t-RX
		#define	PGX_GCP_DELAY_RESET_RX							200			//!< Min. 1ms - Max. 60000ms

		//-------------------------------------------------------------------------------------------------------------
		//		T I M E O U T
		//-------------------------------------------------------------------------------------------------------------
		#define	PGX_GCP_TIMEOUT_MS_TX							5000		//!< Min. 1ms - Max. 60000ms	//Only in Send-Control()
		#define	PGX_GCP_TIMEOUT_MS_RX							5000		//!< Min. 1ms - Max. 60000ms	//Only in Rx()
		#define	PGX_GCP_TIMEOUT_MS_DIAL							1000		//!< Min. 1ms - Max. 60000ms	//All reply answer
		#define PGX_GCP_TIMEOUT_MS_CRC							10000		//!< Min. 1ms - Max. 60000ms	//Onlt in Crc()

		//-------------------------------------------------------------------------------------------------------------		
		//		R E S E T
		//-------------------------------------------------------------------------------------------------------------
		#define PGX_GCP_AUTORESET_TIMEOUT						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE			Reset on none rx reply (PGX_GCP_TIMEOUT_MS_DIAL)
		#define PGX_GCP_AUTORESET_ENGAGE_ENABLE					PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE			Autoreset on engage fail (PGX_GCP_TIMEOUT_MS_TX)
		#define PGX_GCP_AUTORESET_CONTROLBYTE_ENABLE				PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE			Autoreset on send control byte fail (PGX_GCP_TIMEOUT_MS_TX)

		//-------------------------------------------------------------------------------------------------------------		
		//		S T A T U S
		//-------------------------------------------------------------------------------------------------------------
		//migrate to selective compiling?
		#define PGX_GCP_STATUS_SYNC_ENABLE						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_STATUS_MOD_ENABLE						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		
		//-------------------------------------------------------------------------------------------------------------
		//		C R C
		//-------------------------------------------------------------------------------------------------------------
		#define PGX_GCP_CRC_ENABLE								PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		
		//-------------------------------------------------------------------------------------------------------------
		//		F U N C T I O N S
		//-------------------------------------------------------------------------------------------------------------
		//migrate to selective compiling?
		#define	PGX_GCP_REQUEST_ENABLE							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE	
		
		//-------------------------------------------------------------------------------------------------------------
		//		C O N F I G U R A T I O N S
		//-------------------------------------------------------------------------------------------------------------
		//	Warning: Configurations MUST be enabled sequentially.
		//	The first is "Config 01", the second is "Config 02" and so on...
		//	Config 0 is always default enabled and it is not in count.
		//-------------------------------------------------------------------------------------------------------------
		#define PGX_GCP_CONFIGS_NUMBER							1				//!< Number of configurations below enabled. Set to "2" if are enabled "Config 1" and "Config 2">																	
		//-------------------------------------------------------------------------------------------------------------
		// 		C O N F I G   00 								It is always enabled and its length is #1 byte.
		//
		// 		C O N F I G   01
		#define PGX_GCP_BUFFER_RX_01_ENABLE						PGX_ENABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_01_LENGTH						4				//!< Min. 1 - Max. xxxxxx >
		#define	PGX_GCP_BUFFER_RX_01_MODE						PGX_GCP_STRING	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   02
		#define PGX_GCP_BUFFER_RX_02_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_02_LENGTH						1				//!< Min. 1 - Max. xxxxxx >
		#define	PGX_GCP_BUFFER_RX_02_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   03
		#define PGX_GCP_BUFFER_RX_03_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_03_LENGTH						1				//!< Min. 1 - Max. xxxxxx >		
		#define	PGX_GCP_BUFFER_RX_03_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   04
		#define PGX_GCP_BUFFER_RX_04_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_04_LENGTH						1				//!< Min. 1 - Max. xxxxxx >
		#define	PGX_GCP_BUFFER_RX_04_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   05
		#define PGX_GCP_BUFFER_RX_05_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_05_LENGTH						1				//!< Min. 1 - Max. xxxxxx >
		#define	PGX_GCP_BUFFER_RX_05_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   06
		#define PGX_GCP_BUFFER_RX_06_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_06_LENGTH						1				//!< Min. 1 - Max. xxxxxx >		
		#define	PGX_GCP_BUFFER_RX_06_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   07
		#define PGX_GCP_BUFFER_RX_07_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_07_LENGTH						1				//!< Min. 1 - Max. xxxxxx >
		#define	PGX_GCP_BUFFER_RX_07_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   08
		#define PGX_GCP_BUFFER_RX_08_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_08_LENGTH						1				//!< Min. 1 - Max. xxxxxx >
		#define	PGX_GCP_BUFFER_RX_08_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   09
		#define PGX_GCP_BUFFER_RX_09_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_09_LENGTH						1				//!< Min. 1 - Max. xxxxxx >		
		#define	PGX_GCP_BUFFER_RX_09_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   10
		#define PGX_GCP_BUFFER_RX_10_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_10_LENGTH						1				//!< Min. 1 - Max. xxxxxx >
		#define	PGX_GCP_BUFFER_RX_10_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   11
		#define PGX_GCP_BUFFER_RX_11_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_11_LENGTH						1				//!< Min. 1 - Max. xxxxxx >
		#define	PGX_GCP_BUFFER_RX_11_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING

		// 		C O N F I G   12
		#define PGX_GCP_BUFFER_RX_12_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_12_LENGTH						1				//!< Min. 1 - Max. xxxxxx >		
		#define	PGX_GCP_BUFFER_RX_12_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   13
		#define PGX_GCP_BUFFER_RX_13_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_13_LENGTH						1				//!< Min. 1 - Max. xxxxxx >
		#define	PGX_GCP_BUFFER_RX_13_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   14
		#define PGX_GCP_BUFFER_RX_14_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_14_LENGTH						1				//!< Min. 1 - Max. xxxxxx >
		#define	PGX_GCP_BUFFER_RX_14_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   15
		#define PGX_GCP_BUFFER_RX_15_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_15_LENGTH						1				//!< Min. 1 - Max. xxxxxx >		
		#define	PGX_GCP_BUFFER_RX_15_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		// 		C O N F I G   16
		#define PGX_GCP_BUFFER_RX_16_ENABLE						PGX_DISABLE		//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_BUFFER_RX_16_LENGTH						1				//!< Min. 1 - Max. xxxxxx >		
		#define	PGX_GCP_BUFFER_RX_16_MODE						PGX_GCP_BUFFER	//!< Must be: PGX_GCP_BUFFER || PGX_GCP_STRING
		
		//-------------------------------------------------------------------------------------------------------------		
		//		L E D - I N D I C A T O R 
		//-------------------------------------------------------------------------------------------------------------
		#define PGX_GCP_LED_GLOBAL_ENABLE						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		//
		#define PGX_GCP_LED_SCAN_ENABLE							PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		//
		#define PGX_GCP_LED_ENGAGE_ENABLE						PGX_DISABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_LED_DATA_ENABLE							PGX_DISABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_LED_CONFIG_ENABLE						PGX_ENABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_LED_CRC_ENABLE							PGX_DISABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_LED_RESET_ENABLE							PGX_DISABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_LED_COMMAND_ENABLE						PGX_DISABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_LED_STREAMING_ENABLE						PGX_DISABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_LED_TX_ENABLE							PGX_DISABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		#define PGX_GCP_LED_RX_ENABLE							PGX_DISABLE	//!< Must be: PGX_ENABLE  ||  PGX_DISABLE
		//
		#define PGX_GCP_LED_ENGAGE_LAT							L_C0		//!< Must be: <pin-lat-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_DATA_LAT								L_C0		//!< Must be: <pin-lat-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_CONFIG_LAT							L_C0		//!< Must be: <pin-lat-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_CRC_LAT								L_C0		//!< Must be: <pin-lat-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_RESET_LAT							L_C0		//!< Must be: <pin-lat-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_COMMAND_LAT							L_C0		//!< Must be: <pin-lat-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_STREAMING_LAT						L_C0		//!< Must be: <pin-lat-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_TX_LAT								L_C0		//!< Must be: <pin-lat-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_RX_LAT								L_C0		//!< Must be: <pin-lat-name> || PGX_MISSING if not used.
		//
		#define PGX_GCP_LED_ENGAGE_TRIS							T_C0		//!< Must be: <pin-tris-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_DATA_TRIS							T_C0		//!< Must be: <pin-tris-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_CONFIG_TRIS							T_C0		//!< Must be: <pin-tris-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_CRC_TRIS								T_C0		//!< Must be: <pin-tris-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_RESET_TRIS							T_C0		//!< Must be: <pin-tris-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_COMMAND_TRIS							T_C0		//!< Must be: <pin-tris-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_STREAMING_TRIS						T_C0		//!< Must be: <pin-tris-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_TX_TRIS								T_C0		//!< Must be: <pin-tris-name> || PGX_MISSING if not used.
		#define PGX_GCP_LED_RX_TRIS								T_C0		//!< Must be: <pin-tris-name> || PGX_MISSING if not used.
		
		//-------------------------------------------------------------------------------------------------------------
	#endif
#endif /* _PGIMX_GCP_SETUP_PUBLIC_H_ */
 
 	
	
