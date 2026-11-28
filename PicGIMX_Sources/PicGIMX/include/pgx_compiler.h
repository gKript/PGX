/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_compiler.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers

	\file		pgx_compiler.h
	\brief		Compiler setup of PicGIMX: MPLAB XC8 only (the C18 port was dropped on 2026-11-27).
	\attention	Not a public file. It is included by pgx.h, and by the few files that need the delay functions.

	What it provides:
	  - <xc.h> (the device registers of the MCU selected with -mcpu);
	  - the qualifiers of the old C18 code: "rom" is const (in XC8 a const object is placed in program memory),
	    "far" disappears, "near" is __near;
	  - the delay functions of the C18 library (DelayNTCYx), same names and meaning, written on top of _delay().
*/

#ifndef _PGIMX_COMPILER_H_
	#define _PGIMX_COMPILER_H_

	#if ! defined( __XC8 )
		#error	PicGIMX is written for MPLAB XC8 only. Build it with xc8-cc / MPLAB XC8.
	#endif

	#include <xc.h>

	#define rom								const
	#define far
	#define near							__near

	/*	Delay functions with the names of the C18 library (delays.h). Argument n = 0 means 256 for the 8 bit
		versions (the C18 counter wraps). _delay() needs a constant argument, so the loops call it with the
		constant of one round. The exact length is to be measured (gpsim cycle counter). */
	static inline void Delay1TCY( void )					{ _delay( 1 ); }
	static inline void Delay10TCYx( unsigned char n )		{ do { _delay( 10 ); } while ( --n ); }
	static inline void Delay100TCYx( unsigned char n )		{ do { _delay( 100 ); } while ( --n ); }
	static inline void Delay1KTCYx( unsigned char n )		{ do { _delay( 1000 ); } while ( --n ); }
	static inline void Delay10KTCYx( unsigned char n )		{ do { _delay( 10000 ); } while ( --n ); }

#endif
