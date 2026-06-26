/* 
 * File:   PSC.c
 * Author: A73521
 *
 * Created on March 24, 2026, 8:44 PM
 */

#include <stdio.h>
#include <stdlib.h>

#include "mcc_generated_files/input_capture/sccp2.h"

static volatile uint16_t captured_data;

void PSC_CaptureInterruptCallbackFunction(void)
{

	uint32_t temp = DSHOT_CAPTURE.DataRead();
		captured_data = temp << 4;
}

uint16_t PSC_GetData(void){
	return captured_data;
}

void PSC_MainInit(void)
{
	DSHOT_CAPTURE_InputCapture_CallbackRegister(*PSC_CaptureInterruptCallbackFunction);
}