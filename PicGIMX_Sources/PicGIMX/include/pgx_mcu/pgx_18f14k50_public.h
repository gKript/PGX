/*
		PicGIMX : Pic General Interface Module

		\file		pgx_18f14k50_public.h
		\date		2026
		\brief		The public configuration file for the 18F14K50 uController.
		\author		Danilo Zannoni (AsYntote)
		\attention	This file is defined as public and therefore must be edited for proper configuration of the library.
		\attention	DRAFT 2026-11-25: fuse names and values come from a text supplied by the user, NOT checked against the
					datasheet nor compiled. XC8 rejects unknown names: check them against pic18f14k50.h on the first build.
*/

#ifndef _PGIMX_18F14K50_PUBLIC_H_
	#define _PGIMX_18F14K50_PUBLIC_H_

	#ifdef	_GIM_H_
		#ifdef _PGIMX_18F14K50_PRIVATE_H_

			/** CONFIGURATION **************************************************/

			// Oscillator. With the internal oscillator the private file sets FOSC and PLLEN.
			#if ( PGX_USE_INTERNAL_OSC == PGX_DISABLE )
				#pragma	config FOSC			= HS				// External crystal (12 MHz for USB Full Speed)
				#pragma	config PLLEN		= ON				// PLL x4: 12 MHz * 4 = 48 MHz
				#pragma	config PCLKEN		= ON				// Primary clock enabled
			#endif

			#pragma	config CPUDIV			= NOCLKDIV			// CPU at 48 MHz, no division
			#pragma	config USBDIV			= OFF				// USB clock straight from the PLL (48 MHz)

			#pragma	config FCMEN			= OFF
			#pragma	config IESO				= OFF
			#pragma	config PWRTEN			= ON
			#pragma	config BOREN			= SBORDIS			// Brown-out Reset enabled in hardware
			#pragma	config BORV				= 27				// 2.7 V. Options: 19, 22, 27, 30
			#pragma	config WDTEN			= OFF
			#pragma	config WDTPS			= 32768
			#pragma	config MCLRE			= ON				// MCLRE = OFF -> pin 4 becomes input RA3
			#pragma	config HFOFST			= OFF
			#pragma	config STVREN			= ON
			#pragma	config LVP				= OFF
			#pragma	config BBSIZ			= OFF
			#pragma	config DEBUG			= OFF
			// XINST is set in the private file (Extended Instructions Set)
			#pragma	config CP0				= OFF
			#pragma	config CP1				= OFF
			#pragma	config CPB				= OFF
			#pragma	config CPD				= OFF
			#pragma	config WRT0				= OFF
			#pragma	config WRT1				= OFF
			#pragma	config WRTB				= OFF
			#pragma	config WRTC				= OFF
			#pragma	config WRTD				= OFF
			#pragma	config EBTR0			= OFF
			#pragma	config EBTR1			= OFF
			#pragma	config EBTRB			= OFF

			#if ( PGX_VERBOSE == PGX_ENABLE ) && ( PGX_SUGGESTION == PGX_ENABLE )
				#warning	PicGIMX >>> Core >>> Hint >>> Fuse configuration of the 18F14K50 is a DRAFT, verify it with the XC8 header
			#endif
		#else
			#error	PicGIMX >>> This file is public: include pgx_18f14k50.h instead
		#endif
	#endif
#endif /* _PGIMX_18F14K50_PUBLIC_H_ */
