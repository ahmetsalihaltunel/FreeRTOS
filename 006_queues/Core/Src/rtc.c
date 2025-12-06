/*
 * rtc.c
 *
 *  Created on: Oct 21, 2025
 *      Author: ASA
 *
 *
 *      This file contains functions for reading the STM32 RTC (Real-Time Clock)
 * 		and sending the current time and date to the print queue
 */

#include "main.h"
#include <stdio.h>

/**
 * @brief  Reads the current RTC time and date and sends it to the print queue.
 * @note   Uses FreeRTOS queue `q_print` to pass string pointers to the print task.
 */
void show_time_date(void)
{
	static char showtime[40];								// Buffer for formatted time string
	static char showdate[40];								// Buffer for formatted date string

	RTC_DateTypeDef rtc_date;								// Structure to hold RTC date
	RTC_TimeTypeDef rtc_time;								// Structure to hold RTC time

	static char *time = showtime;							// Pointer to time string for queue
	static char *date = showdate;							// Pointer to date string for queue

	// Clear structures before use
	memset(&rtc_date,0,sizeof(rtc_date));
	memset(&rtc_time,0,sizeof(rtc_time));

	// Get the current RTC time
	HAL_RTC_GetTime(&hrtc, &rtc_time, RTC_FORMAT_BIN);
    // Get the current RTC date
	HAL_RTC_GetDate(&hrtc, &rtc_date, RTC_FORMAT_BIN);



	// Format time string as "Current Time&Date: hh:mm:ss"
	sprintf((char*)showtime,"%s:\t%02d:%02d:%02d","\nCurrent Time&Date",rtc_time.Hours, rtc_time.Minutes, rtc_time.Seconds);
	// Send formatted time to print queue
	xQueueSend(q_print,&time,portMAX_DELAY);

	// Format date string as "dd-mm-yyyy"
	sprintf((char*)showdate,"\t%02d-%02d-%4d\n",rtc_date.Date, rtc_date.Month, 2000 + rtc_date.Year);
	// Send formatted date to print queue
	xQueueSend(q_print,&date,portMAX_DELAY);

}
