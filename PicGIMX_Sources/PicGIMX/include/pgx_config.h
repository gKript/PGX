/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_config.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers

	\file		pgx_config.h
	\brief		Configuration written by the PicGIMX Builder (Gim, "export configuration"). This is the default copy:
				nothing is generated, so every value comes from the *_setup_public.h files.
	\attention	Do not edit by hand. The Builder replaces this file with the generated one (PGIMX_CONFIG_GENERATED = PGX_YES).
				See PicGim/SPEC_PGIMX_CONFIG.md, section 3.

	How it works: pgx.h includes this file first. Every setting of the *_setup_public.h files is written as
		#ifndef NAME
			#define NAME value
		#endif
	so a value defined here wins over the one written by hand.
	Numbers are integers with the unit in the name (for example PGX_CLOCK_HZ, PGX_USER_SUPPLY_MV): the
	preprocessor of XC8 does not accept decimal numbers in #if.
*/

#ifndef _PGIMX_CONFIG_H_
	#define _PGIMX_CONFIG_H_

	#define PGIMX_CONFIG_GENERATED				PGX_NO		//!< PGX_YES in the file written by the Builder

#endif
