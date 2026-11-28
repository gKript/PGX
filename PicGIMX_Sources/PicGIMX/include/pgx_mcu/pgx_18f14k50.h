/*
		PicGIMX : Pic General Interface Module

		\file		pgx_18f14k50.h
		\date		2026
		\brief		The private configuration file for the 18F14K50 uController.
		\author		Danilo Zannoni (AsYntote)
		\attention	DRAFT 2026-11-25: written WITHOUT compiler and WITHOUT the fuse table of the datasheet.
					Pin names are from the user-provided pinout of the 20 pin package (PDIP/SOIC/SSOP).
					SDO (RC7) and SS (RC6) are from memory and must be verified.
					Fuses in the public file: from a text supplied by the user, to be verified with the XC8 header.
					See PicGim\PROXIMA_CHECKLIST.md.
*/

#ifndef _PGIMX_18F14K50_PRIVATE_H_
	#define _PGIMX_18F14K50_PRIVATE_H_

	//---[ Internal Oscillator ]---
	#if defined( PGX_DOXYGEN )
		#undef		PGX_USE_INTERNAL_OSC
		#define		PGX_USE_INTERNAL_OSC		PGX_ENABLE
	#elif ( PGIMX_ALL_MODULES_DISABLED == PGX_ENABLE ) && ( PGX_PROJECT_STATE == PGX_DEBUG )
		#undef		PGX_USE_INTERNAL_OSC
		#define		PGX_USE_INTERNAL_OSC		PGX_DISABLE
	#endif
	#if ( PGX_USE_INTERNAL_OSC == PGX_ENABLE )
		#include "pgx_int_osc.h"
		#ifdef _GIM_H_
			#pragma	config FOSC		= IRC					//!< Internal oscillator, RA4 and RA5 as I/O
			#pragma	config PLLEN	= OFF					//!< PLL off with the internal oscillator (16 MHz)
			#pragma	config PCLKEN	= ON
		#endif
		#undef	PGX_CLOCK_HZ
		#define	PGX_CLOCK_HZ 16000000UL							//!< Re-define new oscillator frequency (HFINTOSC 16 MHz, IRCF = 111, no PLL)
		#if	defined( _GIM_H_ ) && PGX_VERBOSE == PGX_ENABLE
			#warning	PicGIMX >>> Core >>> Using INTERNAL oscillator requested by user ( PGX_CLOCK_HZ [Hz] )
		#endif
	#else
		#if	defined( _GIM_H_ ) && PGX_VERBOSE == PGX_ENABLE
			#warning	PicGIMX >>> Core >>> Using EXTERNAL oscillator configured by user ( PGX_CLOCK_HZ [Hz] )
		#endif
	#endif
	//---[ END Internal Oscillator ]---

	//---[ Public ]---
	#include "./pgx_mcu/pgx_18f14k50_public.h"
	//---[ END Public ]---

	//---[ Extended Instructions Set ]--- SUPPORTED
	#ifdef _GIM_H_
		#if defined( __EXTENDED18__ )
			#pragma	config XINST = ON
			#if	( PGX_VERBOSE == PGX_ENABLE )
				#warning	PicGIMX >>> Core >>> Extended Instructions Set successful activated
			#endif
		#else
			#pragma	config XINST = OFF
			#if	( PGX_VERBOSE == PGX_ENABLE ) && ( PGX_SUGGESTION == PGX_ENABLE )
				#warning	PicGIMX >>> Core >>> Hint >>> TRADITIONAL code activated but EXTENDED Instructions Set is available with this MCU. Keep on mind!
			#endif
		#endif
	#endif
	//---[ END Extended Instructions Set ]---

	//---[ Hardware Resources ]---
	#define		PGX_PIN_NUMBER				20					//!<	The number of pins

	#define		PGX_TCYCLEPERI				4					//!<	The number of cycles required for an instruction for the family PIC18
	#define		PGX_MAX_OSC_FREQ_HZ				48000000UL				//!<	The maximum working frequency [Hz] for this specific processor

	#define		PGX_MAX_RAM					768					//!<	The maximum amount of RAM (256 bytes are dual-access, shared with USB)
	#define		PGX_MAX_EEPROM				256					//!<	If ( PGX_MAX_EEPROM == 0 ) there is no EEPROM memory

	#define		PGX_MCU_SUPPLY_MV_MAX		5500				//!<	The maximum power supply voltage [mV]
	#define		PGX_MCU_SUPPLY_MV_MIN		1800				//!<	The minimum power supply voltage [mV]

	#define		PGX_ADC_RES_BITS				10					//!<	ADC resolution bits
	#define		PGX_ADC_RES_STEPS			1024				//!<	ADC resolution steps.

	#define		PGX_PWM_1_MODE				PGX_ENHANCED			//!<	Available mode: PGX_NONE, PGX_STANDARD or PGX_ENHANCED (one ECCP module)
	#define		PGX_PWM_2_MODE				PGX_NONE				//!<	Available mode: PGX_NONE, PGX_STANDARD or PGX_ENHANCED
	#define		PGX_PWM_FOSC_DIVIDER			4					//!<	Internal clock divider to drive timer

	#define		PGX_SERIAL_TX_TRIS			TRISBbits.TRISB7	//!<	Tx pin of USART port
	#define		PGX_SERIAL_RX_TRIS			TRISBbits.TRISB5	//!<	Rx pin of USART port

	#define		PGX_SPI_SDO_TRIS				TRISCbits.TRISC7	//!<	SPI output; Set tris to '0' as output (to be verified)
	#define		PGX_SPI_SDI_TRIS				TRISBbits.TRISB4	//!<	SPI input; Tris is automatically controlled by the SPI module
	#define		PGX_SPI_SCK_TRIS				TRISBbits.TRISB6	//!<	SPI clock; Master mode: set tris to '0' as output; Slave mode: set tris to '1' as input
	#define		PGX_SPI_SS_TRIS				TRISCbits.TRISC6	//!<	SPI slave-select (to be verified)

	#define		PGX_I2C_SDA_TRIS				TRISBbits.TRISB4	//!<	I2C data I/O
	#define		PGX_I2C_SCL_TRIS				TRISBbits.TRISB6	//!<	I2C clock

	#define		PGX_HW_PIN_SERIAL_TX			10					//!<	Serial(Uart)transmission hardware pin number
	#define		PGX_HW_PIN_SERIAL_TX_N		RB7					//!<	Serial(Uart)transmission hardware pin name
	#define		PGX_HW_PIN_SERIAL_RX			12					//!<	Serial(Uart)reception hardware pin number
	#define		PGX_HW_PIN_SERIAL_RX_N		RB5					//!<	Serial(Uart)reception hardware pin name
	#define		PGX_HW_PIN_SPI_SDI			13					//!<	SPI Input hardware pin number
	#define		PGX_HW_PIN_SPI_SDI_N			RB4					//!<	SPI Input hardware pin name
	#define		PGX_HW_PIN_SPI_SDO			9					//!<	SPI Output hardware pin number (to be verified)
	#define		PGX_HW_PIN_SPI_SDO_N			RC7					//!<	SPI Output hardware pin name (to be verified)
	#define		PGX_HW_PIN_SPI_SCK			11					//!<	SPI Clock hardware pin number
	#define		PGX_HW_PIN_SPI_SCK_N			RB6					//!<	SPI Clock hardware pin name
	#define		PGX_HW_PIN_SPI_SS			8					//!<	SPI Slave Select hardware pin number (to be verified)
	#define		PGX_HW_PIN_SPI_SS_N			RC6					//!<	SPI Slave Select hardware pin name (to be verified)
	#define		PGX_HW_PIN_PWM1				5					//!<	PWM1 output hardware pin number
	#define		PGX_HW_PIN_PWM1_N			RC5					//!<	PWM1 output hardware pin name
	// PGX_HW_PIN_IRQ_INT0..2: pins not in the pinout provided, to be added from the datasheet
	// PGX_HW_PIN_PWM2: this MCU has no second PWM output

	#define		PGX_HW_PIN_USB_DPOS			19					//!<	USB Positive Data hardware pin number
	#define		PGX_HW_PIN_USB_DPOS_N		RA0					//!<	USB Positive Data hardware pin name
	#define		PGX_HW_PIN_USB_DNEG			18					//!<	USB Negative Data hardware pin number
	#define		PGX_HW_PIN_USB_DNEG_N		RA1					//!<	USB Negative Data hardware pin name
	//---[ END Hardware Resources ]---

#endif /* _PGIMX_18F14K50_PRIVATE_H_ */
