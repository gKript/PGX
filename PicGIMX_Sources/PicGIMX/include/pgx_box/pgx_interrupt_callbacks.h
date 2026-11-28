//
// pgx_interrupt_callbacks.h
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

/*!		\file			pgx_interrupt_callbacks.h
		\version		0.5-0
		\date			2002 - 2014
		\brief			
		\details		
		\author			Danilo Zannoni (AsYntote)
		\author			Corrado Tumiati (SkyMatrix)
		\copyright		Released under the terms of the GNU General Public License v2<BR>
						[ http://gkript.org/gk_gpl_v2.php ]
		\attention		This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#if	( PGIMX_EVENTS == PGX_ENABLE )

	#ifndef _PGIMX_INTERRUPTS_CALLBACKS_H_
		#define	_PGIMX_INTERRUPTS_CALLBACKS_H_
		
		#include "pgx_define.h"
		
		#if ( PGX_EVENT_AUTO_HANDLER == PGX_DISABLE )
			/*!
				\brief	This is the call for the User Interrupt Handler. \n The code for this function must be placed by the user in the relative function in pgx_interrupt_callbacks.c  
				\attention	Please note that in any case \b PicGIMX will put the my_isr() function in the interrupt vector. \n So, upon receipt of an interrupt, my_isr() is called, and it calls pgx_event_occurred(), which takes care of calling the correct handler and clearing the event bit. \n If you want to manage interrupts completely on your own, you must disable the module entirely. Please see the \b caller \b graph for this function.
				\see \ref interruptconfenm
			*/
			char	pgx_event_user_handler( void );
		#endif

		#if ( PGX_EVENT_SET_INT0 == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_INT0 . 
			*/
//			void (*pgx_interrupts_event_int0)( void );
		#endif
		#if ( PGX_EVENT_SET_INT1 == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_INT1 . 
			*/
//			void (*pgx_interrupts_event_int1)( void );
		#endif
		#if ( PGX_EVENT_SET_INT2 == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_INT2 . 
			*/
//			void (*pgx_interrupts_event_int2)( void );
		#endif
		#if ( PGX_EVENT_SET_TMR0 == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_TMR0 . 
			*/
//			void (*pgx_interrupts_event_tmr0)( void );
		#endif
		#if ( PGX_EVENT_SET_TMR1 == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_TMR1 . 
			*/
//			void (*pgx_interrupts_event_tmr1)( void );
		#endif		
		#if ( PGX_EVENT_SET_TMR2 == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_TMR2 . 
			*/
			void (*pgx_interrupts_event_tmr2)( void );
		#endif		
		#if ( PGX_EVENT_SET_RB0 == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_RB0 . 
			*/
			void (*pgx_interrupts_event_rbo)( void );
		#endif
		#if ( PGX_EVENT_SET_AD == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_AD . 
			*/
			void (*pgx_interrupts_event_ad)( void );
		#endif
		#if ( PGX_EVENT_SET_USARTRC == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_USARTRC . 
			*/
			void (*pgx_interrupts_event_usartrc)( void );
		#endif
		#if ( PGX_EVENT_SET_USARTTX == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_USARTTX . 
			*/
			void (*pgx_interrupts_event_usarttx)( void );
		#endif
		#if ( PGX_EVENT_SET_SSP == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_SSP . 
			*/
			void (*pgx_interrupts_event_ssp)( void );
		#endif
		#if ( PGX_EVENT_SET_CCP1 == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_CCP1 . 
			*/
			void (*pgx_interrupts_event_ccp1)( void );
		#endif
		#if ( PGX_EVENT_SET_CCP2 == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_CCP2 . 
			*/
			void (*pgx_interrupts_event_ccp2)( void );
		#endif
		#if ( PGX_EVENT_SET_OSCF == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_OSCF . 
			*/
			void (*pgx_interrupts_event_oscf)( void );
		#endif
		#if ( PGX_EVENT_SET_CM == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_CM . 
			*/
			void (*pgx_interrupts_event_cm)( void );
		#endif
		#if ( PGX_EVENT_SET_EE == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_EE . 
			*/
			void (*pgx_interrupts_event_ee)( void );
		#endif
		#if ( PGX_EVENT_SET_BCL == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_EVENT_SET_BCL . 
			*/
			void (*pgx_interrupts_event_bcl)( void );
		#endif
		#if ( PGX_INTERRUPT_HLVD == PGX_ENABLE )
			/*!	
				\brief	This is the callback for the event \ref PGX_INTERRUPT_HLVD . 
			*/
			void (*pgx_interrupts_event_hlvd)( void );
		#endif
		
	#endif /* _PGIMX_INTERRUPTS_CALLBACKS_H_ */
#endif


