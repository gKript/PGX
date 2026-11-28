/*
	Editor set :	Fixed width fonts - Expandtab OFF - Tabstop 4

	File name :		pgx_adc.h
	Project :		PicGim - Generic Information Manager for Microchip (C) PIC18F (R) family uControllers
	Author :		Danilo Zannoni (asyntote) - Corrado Tumiati (skymatrix)

	Current Milestone :		0.5
	Current version :		0.5-0
	Since version :			0.1-0
	Deprecated version :	This file is not deprecated.

	See also related :		pgx_adc.c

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
		\file		pgx_adc.h
		\version	0.5-0
		\date		2002 - 2015
		\brief		It configures and manages the ADC module, calculating and setting the necessary parameters.
		\author		Danilo Zannoni (asyntote)
		\author		Corrado Tumiati (skymatrix)
		\copyright	PicGIMX is part of the We.PIC project. \n
					PicGIMX is released under the terms of the GNU General Public License V3. \n
					Each part of <b>We.PIC project</b> is released under the GNU General Public License V3. \n
					[ http://www.gnu.org/licenses/gpl-3.0.html ]
		\attention	This is not a public file and therefore should not be edited. \n We suggest that you edit this file only if necessary and only if you know what you are doing. \n
*/

#ifndef _PGIMX_ADC_H

#include "pgx_custom_type.h"

	#define _PGIMX_ADC_H
	
	#if ( PGIMX_AD_CONVERTER == PGX_ENABLE )
	
		#define	PGX_ADC_ERROR					100					//!<	This error indicates a generic ADC error.
		#define	PGX_ADC_ERROR_TOO_AVERAGE		101					//!<	This error indicates that averages required are more than the maximum allowed.
		#define	PGX_ADC_ERROR_NO_AVERAGE			102					//!<	This error indicates that averages function return only one acquisition due to ADinterrupt enabled. The average function work only with AD interrupt disabled.

		#define	PGX_FOSC_PARAM					1					//!<	The \e parameter FOSC for the pgx_adc_set() function. \n With this you can choose the FOSC value.
		#define	PGX_TAD_PARAM					2					//!<	The \e parameter TAD for the pgx_adc_set() function. \n With this you can choose the TAD value.
		#define	PGX_ANALOG_CHANNELS_PARAM		3					//!<	The \e parameter CHANNELS for the pgx_adc_set() function. \n With this you can choose the number of AD channels.
		#define	PGX_JUSTIFICATION_PARAM			4					//!<	The \e parameter JUSTIFICATION for the pgx_adc_set() function. \n With this you can choose if you want the result justified to the right or to the left.
		#define	PGX_ADC_MODULE					5					//!<	The \e parameter ADC for the pgx_adc_set() function. \n With this you can turn ON or OFF the ADC device.
		#define	PGX_USER_SCALE_MIN				6
		#define	PGX_USER_SCALE_MAX				7
		
		#define	PGX_JUSTIFIED_RIGHT				1   				//!<	To justify the result on the right.
		#define	PGX_JUSTIFIED_LEFT				0   				//!<	To justify the result on the left.
	    										
		#define	PGX_FOSC_MASK					0b00000111			//!<	The mask to write correctly in the register the FOSC parameter.
		#define	PGX_FOSC_2						0b11111000			//!<	A FOSC value.
		#define	PGX_FOSC_4						0b11111100			//!<	A FOSC value.
		#define	PGX_FOSC_8						0b11111001			//!<	A FOSC value.
		#define	PGX_FOSC_16						0b11111101			//!<	A FOSC value.
		#define	PGX_FOSC_32						0b11111010			//!<	A FOSC value.
		#define	PGX_FOSC_64						0b11111110			//!<	A FOSC value.
		
		#define	PGX_TAD_MASK						0b00111000			//!<	The mask to write correctly in the register the TAD parameter.
		#define	PGX_TAD_12						0b11101111			//!<	A TAD value.
		#define	PGX_TAD_16						0b11110111			//!<	A TAD value.
		#define	PGX_TAD_20						0b11111111			//!<	A TAD value.
		
		#define	PGX_ANALOG_CHANNELS_MASK			0b00001111			//!<	The mask to write correctly in the register the number of analogue channels to use.
		#define	PGX_1_CHANNEL					2					//!<	To use 1 ADC channels.
		#define	PGX_2_CHANNELS					3					//!<	To use 2 ADC channels.
		#define	PGX_3_CHANNELS					4					//!<	To use 3 ADC channels.
		#define	PGX_4_CHANNELS					5					//!<	To use 4 ADC channels.
		#define	PGX_5_CHANNELS					6					//!<	To use 5 ADC channels.
		#define	PGX_6_CHANNELS					7					//!<	To use 6 ADC channels.
		#define	PGX_7_CHANNELS					8					//!<	To use 7 ADC channels.
		#define	PGX_8_CHANNELS					9					//!<	To use 8 ADC channels.
		
		#define	PGX_CH_MASK						0b00111100			//!<	The mask to write correctly in the register the selected channel to be sampled.
		#define	PGX_CH_0							0b11000011			//!<	To select the ADC channel 0.
		#define	PGX_CH_1							0b11000111			//!<	To select the ADC channel 1.
		#define	PGX_CH_2							0b11001011			//!<	To select the ADC channel 2.
		#define	PGX_CH_3							0b11001111			//!<	To select the ADC channel 3.
		#define	PGX_CH_4							0b11010011			//!<	To select the ADC channel 4.
		#define	PGX_CH_5							0b11010111			//!<	To select the ADC channel 5.
		#define	PGX_CH_6							0b11011011			//!<	To select the ADC channel 6.
		#define	PGX_CH_7							0b11011111			//!<	To select the ADC channel 7.

		#define	PGX_MAX_AVERAGE					250				//!<	Maximum number of readings in a sample.


		/*!
		 *	\brief			This is the initialization function of the ADC handler module.
		 *	\warning		Internal use only.
		 *	\deprecated		Do not call directly. Already called in pgx_initialize()
		 */
		void		pgx_adc_init					( void );
		
		/*!
		 *	\brief		This is the function to set the main parameters of the module. 
			\return		Nothing.
		 	\param		parameter	Is the main parameter you want to set. 	Possible value : \n
								\ref PGX_TAD_PARAM :				The \e parameter TAD for the pgx_adc_set() function. \n With this you can choose the TAD value. \n
								\ref PGX_FOSC_PARAM :			The \e parameter FOSC for the pgx_adc_set() function. \n With this you can choose the FOSC value. \n
								\ref PGX_ADC_MODULE :			The \e parameter ADC for the pgx_adc_set() function. \n With this you can turn ON or OFF the ADC device. \n
								\ref PGX_JUSTIFICATION_PARAM :	The \e parameter JUSTIFICATION for the pgx_adc_set() function. \n With this you can choose if you want the result justified to the right or to the left. \n 
								\ref PGX_ANALOG_CHANNELS_PARAM :	The \e parameter CHANNELS for the pgx_adc_set() function. \n With this you can choose the number of AD channels. \n
								\ref PGX_USER_SCALE_MIN :		The \e parameter CHANNELS for the pgx_adc_set() function. \n With this you can choose the minimum value of the user scal
								\ref PGX_USER_SCALE_MAX :		The \e parameter CHANNELS for the pgx_adc_set() function. \n With this you can choose the maximum value of the user scal


			\param		value		The value of the relative parameter. \n
									Possible value : Refer to the table below. \n
			\image		html		param_adc_set.png
			\test	This function set the error status if the \ref SWG_error is enabled . \n \n
						\b PGX_OK : Everything is ok. \n
						\b PGX_ADC_ERROR : It was probably requested a non-existent parameter. \n
		*/
		void		pgx_adc_set					( _pgx_Uint8 parameter , _pgx_Uint8 value );
		
		/*!
			\brief		When this function is called the acquisition is carried out.
			\param		channel		Indicates the channel on which to make the acquisition. Possible value : \n
								\ref PGX_CH_0 : To select the ADC channel 0. \n
								\ref PGX_CH_1 : To select the ADC channel 1. \n
								\ref PGX_CH_2 : To select the ADC channel 2. \n
								\ref PGX_CH_3 : To select the ADC channel 3. \n
								\ref PGX_CH_4 : To select the ADC channel 4. \n
								\ref PGX_CH_5 : To select the ADC channel 5. \n
								\ref PGX_CH_6 : To select the ADC channel 6. \n
								\ref PGX_CH_7 : To select the ADC channel 7. \n
			\return		The value of the sampling.
			\test		This function does not change the error status.
		*/
		_pgx_Uint16	pgx_adc_start				( _pgx_Uint8 channel );
		
		/*!
			\brief		This function returns the value of the last acquisition made.
			\param 		Nothing.
			\return		The value of the last sampling.
			\test		This function does not change the error status.
		*/
		_pgx_Uint16	pgx_adc_get					( void );

		#if ( PGX_ADC_GET_USER_SCALE == PGX_ENABLE )
			/*!
				\brief		This function returns the value of the last acquisition made in a user-specified range.
				\param 		Min	The minimum value of the user scale.
				\param 		Max	The maximum value of the user scale.
				\return		The value of the last sampling in a user-specified range.
				\test		This function does not change the error status.
			*/
			_pgx_int16	pgx_adc_get_user_scale		( _pgx_int16 Min , _pgx_int16 Max );
		#endif

		#if ( PGX_ADC_START_AVG == PGX_ENABLE )
			/*!
				\brief		This function acquires with [n] averages.
				\param		channel		Indicates the channel on which to make the acquisition. Possible value : \n
									\ref PGX_CH_0 : To select the ADC channel 0. \n
									\ref PGX_CH_1 : To select the ADC channel 1. \n
									\ref PGX_CH_2 : To select the ADC channel 2. \n
									\ref PGX_CH_3 : To select the ADC channel 3. \n
									\ref PGX_CH_4 : To select the ADC channel 4. \n
									\ref PGX_CH_5 : To select the ADC channel 5. \n
									\ref PGX_CH_6 : To select the ADC channel 6. \n
									\ref PGX_CH_7 : To select the ADC channel 7. \n
				\param		average		How do acquisition.
				\return		\b The \b value of the sampling averaged or \b -1 if something wrong. \n
				\test	This function set the error status if the \ref SWG_error is enabled . \n \n
							\b PGX_OK : Everything is ok. \n
							\b PGX_ADC_ERROR_TOO_AVERAGE : This error indicates that averages required are more than the maximum allowed. \n
			*/
			_pgx_Uint16	pgx_adc_start_avg			( _pgx_Uint8 channel , _pgx_Uint8 average );
		#endif
	
		#if ( PGX_ADC_GET_PERC == PGX_ENABLE )
			/*!
				\brief		This function returns the value as a percentage ( 0 - 100 ) of the last acquisition made.
				\param 		Nothing.
				\return		The percentage of the last sampling.
				\test		This function does not change the error status.

			*/
			_pgx_Uint8	pgx_adc_get_perc				( void );
		#endif
		
		#if ( PGX_ADC_GET_PERC_F == PGX_ENABLE )
			/*!
				\brief		This function returns the float percentage value of the last acquisition made.
				\param 		Nothing.
				\return		The percentage of the last sampling.
				\test		This function does not change the error status.

			*/
			float	pgx_adc_get_perc_f				( void );
		#endif
	#endif
#endif

/*!

	\page	HWI_adc		Analog to Digital

		\tableofcontents

		\image html adc_img.png

		We have developed the ADC module to manage up to 8 channels of AD irrespective of how many channels each MCU may have available. [An0 - AN7] \n If this our choice can bring some problems do not hesitate to inform us by writing to info@gkript.org  \n
		To maximally simplify the use of the ADC module have been set by default the FOSC and the TAD. \n
		\code
			pgx_adc_set( PGX_FOSC_PARAM , PGX_FOSC_16 );
			pgx_adc_set( PGX_TAD_PARAM , PGX_TAD_16 );
		\endcode
		The user can freely set them later. \n
		\note	This module is associated to an interrupt signal : \ref PGX_EVENT_SET_AD \n It is possible to find out how to use it in this section : \ref adcinterrupthowto \n 
		
		\n \n

		\section	adcconf		Module configuration

			\htmlonly <hr> \endhtmlonly
			\endcode
			<p>
			In order to use this module, it must be enabled in: \n
				\arg \b pgx_module_setup_public.h : the main management file for the modules that must be edited to enable only the required modules for your project. \n In this file there are these configurations  : \n \n
					&nbsp;&nbsp;&nbsp;&nbsp; \ref adcerruptconfen 
					
					&nbsp;\n \n

				\attention	Here is a link to the file: \ref pgx_adc.h \n
							This is not a public file and therefore should not be edited. \n
							We suggest that you edit this file only if necessary and only if you know what you are doing. \n
			</p>
			\n \n \n

			\subsection	adcerruptconfen		Module enabling
				\htmlonly <hr> \endhtmlonly
				\code
					#define PGIMX_AD_CONVERTER					PGX_DISABLE
				\endcode
					This define enables or disables the module.<br>
				\htmlonly
					It must be:<br>
				\endhtmlonly
					\arg \b PGX_ENABLE : Interrupts module enabled.
					\arg \b PGX_DISABLE : Interrupts module disabled.
					\endcode
					
					\subsubsection	adcmodenref		References
						\li \e File : pgx_module_setup_public.h \n
						\li \e Reference : \ref PGIMX_AD_CONVERTER \n
				
		\section	adccsdwun		Functions
			\htmlonly <hr> \endhtmlonly
			After it has been enabled and configured the module you can refer to this set of functions to use it. \n
			
			\attention	This module can use the \b Error \b Handling \b Module : \ref SWG_error \n
						In the \e TEST section of each function is specified which values ​​are set and in which cases. \n
						Please refer to the specific documentation of the file header: \ref pgx_adc.h 

			\htmlonly <br> \endhtmlonly

			\subsection	adcprivfunc	Private functions
				\note By \b "private" we mean a function that should not be used in user code. \n In this documentation the private functions are marked as \e Deprecated. \n \b PicGIMX internally uses these functions to properly manage the module. \n Of course you are always free to use them if you think they are useful.

				\arg \b pgx_adc_init() : This is the initialization function of AD handler module.

				\htmlonly <br><br> \endhtmlonly
				
			\subsection	adcpubfunc	Public functions
				\endcode
				
				\arg \b pgx_adc_set() : This is the function to set the main parameters of the module. 
				\arg \b pgx_adc_start() : When this function is called the acquisition is carried out. 
				\arg \b pgx_adc_start_avg() : When this function is called the acquisition is carried out with [n] averages.
				\arg \b pgx_adc_get() : This function returns the value of the last acquisition made.
				\arg \b pgx_adc_get_perc() : This function returns the value as a percentage ( 0 - 100 ) of the last acquisition made.
				\arg \b pgx_adc_get_perc_f()	: This function returns the value as a percentage in float ( 0.0 - 100.0 ) of the last acquisition made.
				
				\endcode
				
			\htmlonly <br><br> \endhtmlonly
			

	\section	adcexampleuse	A code example
		\htmlonly <hr> \endhtmlonly
			
		Here is a simple example of how to use the module in your code. 
		\warning	In order to compile this example, the module must be enabled and properly configured.
		
		\code
			...
			
			pgx_adc_set( PGX_ANALOG_CHANNELS_PARAM , PGX_1_CHANNEL );
			pgx_adc_set( PGX_ADC_MODULE , PGX_ON );
			pgx_adc_start( PGX_CH_0 );
			result = pgx_adc_get();
			
			...
		\endcode

		\htmlonly <br><br> \endhtmlonly
		
	\section	adcinterrupthowto	Using this module with interrupts
		\endhtmlonly
	
		If the interrupt handling is enable is possible, through the interrupt signal \ref PGX_EVENT_SET_AD, have an interrupt at every end of conversion. \n 
		If using the \b Automatic \b Interrupts \b Handler pgx_event_auto_handler() will call the user attached callback.\n
		So once entered the code inside the callback it will be executed at every end of conversion. \n 
		
		\b References : \n
			Interrups configuration :\ref iterruptconf \n
			Internal interrupts configuration : \ref interdefinesintern \n 
			Callback configuration : \ref interruptcallbackhowto \n 
			

		\htmlonly <br><br> \endhtmlonly
		
*/


