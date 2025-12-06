/*
 * task_handler.c
 *
 *  Created on: Oct 21, 2025
 *      Author: ASA
 *
 *
 *      *  This file contains FreeRTOS tasks and handlers for:
 *  	- Menu display and selection
 *  	- Command processing
 *  	- LED effects
 *  	- RTC (Date/Time) configuration
 */

#include "main.h"
#include <stdio.h>

// Function prototypes
void process_command(command_t *cmd);
int extract_command(command_t *cmd);
void show_time_date();

// Message for invalid
const char *msg_inv = "//// Invalid Option////n";


/*---------------------------------------------------
 * Menu Task
 * - Displays main menu
 * - Waits for user command via notification
 * - Notifies other tasks according to selection
 *--------------------------------------------------*/
void menu_task(void *param)
{
	uint32_t cmd_addr;
	command_t *cmd;
	int option;

	const char* msg_menu = "=======================\n"
						   "          Menu         |\n"
			   	   	   	   "=======================\n"
			   	   	   	   "Led Effect    ----> 0\n"
						   "Date and Time ----> 1\n"
						   "Exit          ----> 2\n"
						   "Enter your choice : ";

	while(1)
	{
		// Print menu via print queue
		xQueueSend(q_print, &msg_menu, portMAX_DELAY);

		// Wait for a command notification from cmd_handler_task
		xTaskNotifyWait(0, 0, &cmd_addr, portMAX_DELAY);
		cmd = (command_t*)cmd_addr;

		// Notify the selected task
		if(cmd->len == 1)
		{
			option = cmd->payload[0] -'0';				// Convert ASCII to integer

			switch(option)
			{
			case 0:	// LED effect menu
				curr_state = sLedEffect;
				xTaskNotify(handle_led_task, 0, eNoAction);
				break;

			case 1:	// RTC menu
				curr_state = sRtcMenu;
				xTaskNotify(handle_rtc_task, 0, eNoAction);
				break;

			case 2:	// Exit

				break;

			default:	// Invalid input
				xQueueSend(q_print, &msg_inv, portMAX_DELAY);
				continue;
			}

		}
		else
		{
			// Input length not 1 → invalid
			xQueueSend(q_print, &msg_inv, portMAX_DELAY);
			continue;
		}

		// Wait to run again when some other task notifies
		xTaskNotifyWait(0, 0, NULL, portMAX_DELAY);

	}

}

/*---------------------------------------------------
 * Command Handler Task
 * - Waits for UART command notification
 * - Processes received command
 *--------------------------------------------------*/
void cmd_handler_task(void *param)
{
	BaseType_t ret;
	command_t cmd;

	while(1)
	{
		// Wait the notify
		ret = xTaskNotifyWait(0, 0, NULL, portMAX_DELAY);

		if(ret == pdTRUE)
		{
			process_command(&cmd);
		}
	}
}

/*---------------------------------------------------
 * Process Command
 * - Sends the command to the proper task based on
 *   the current state
 *--------------------------------------------------*/
void process_command(command_t *cmd)
{
	extract_command(cmd);	// Fill cmd->payload from queue

	switch(curr_state)
	{

	case sMainMenu:
		xTaskNotify(handle_menu_task, (uint32_t)cmd, eSetValueWithOverwrite);
	break;

	case sLedEffect:
			xTaskNotify(handle_led_task, (uint32_t)cmd, eSetValueWithOverwrite);
	break;

	case sRtcMenu:
	case sRtcTimeConfig:
	case sRtcDateConfig:
			xTaskNotify(handle_rtc_task, (uint32_t)cmd, eSetValueWithOverwrite);
	break;

	}

}

/*---------------------------------------------------
 * Extract Command
 * - Reads characters from UART queue until '\n'
 * - Fills the command payload and length
 *--------------------------------------------------*/
int extract_command(command_t *cmd)
{
	uint8_t item;
	BaseType_t status;

	status = uxQueueMessagesWaiting(q_data);	// Check if any data in queue

	if(!status) return -1;


	uint8_t i = 0;

	do
	{
		status = xQueueReceive(q_data, &item, 0);
		if(status == pdTRUE) cmd->payload[i++] = item;
	}while(item != '\n');

	cmd->payload[i-1] = '\0';
	cmd->len = i-1;

	return 0;
}

/*---------------------------------------------------
 * Print Task
 * - Receives message pointers from queue
 * - Sends strings to UART
 *--------------------------------------------------*/
void print_task(void *param)
{
	uint32_t *msg;

	while(1)
	{
		xQueueReceive(q_print, &msg, portMAX_DELAY);
		HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen((char*)msg), HAL_MAX_DELAY);
	}
}

/*---------------------------------------------------
 * LED Task
 * - Displays LED effect menu
 * - Executes chosen effect
 * - Notifies menu task after selection
 *--------------------------------------------------*/
void led_task(void *param)
{
	uint32_t cmd_addr;
	command_t *cmd;
	const char* msg_led = "========================\n"
						  "|      LED Effect       |\n"
						  "========================\n"
						  "(none,e1,e2,e3,e4)\n"
						  "Enter your choice : ";

	while(1){
		// Wait for notification (Notify wait)
		xTaskNotifyWait(0, 0, NULL, portMAX_DELAY);

		// Print LED menu
		xQueueSend(q_print, &msg_led, portMAX_DELAY);

		// Wait for LED command
		xTaskNotifyWait(0, 0, &cmd_addr, portMAX_DELAY);
		cmd = (command_t*)cmd_addr;

		if(cmd->len <= 4)
		{
			if(! strcmp((char*)cmd->payload,"none"))
				led_effect_stop();
			else if (! strcmp((char*)cmd->payload,"e1"))
				led_effect(1);
			else if (! strcmp((char*)cmd->payload,"e2"))
				led_effect(2);
			else if (! strcmp((char*)cmd->payload,"e3"))
				led_effect(3);
			else if (! strcmp((char*)cmd->payload,"e4"))
				led_effect(4);
			else
				// Print invalid message
				xQueueSend(q_print, &msg_inv, portMAX_DELAY);
		}else
			// Print invalid message
			xQueueSend(q_print, &msg_inv, portMAX_DELAY);

		// Update state variable
		curr_state = sMainMenu;

		// Notify menu task
		xTaskNotify(handle_menu_task,0,eNoAction);

	}
}

/*---------------------------------------------------
 * RTC Task
 * - Displays RTC menu and current time/date
 * - Handles time/date configuration
 * - Notifies menu task after completion
 *--------------------------------------------------*/
void rtc_task(void *param)
{
	const char* msg_rtc1 =  "========================\n"
							"|         RTC          |\n"
							"========================\n";

	const char* msg_rtc2 =  "Configure Time            ----> 0\n"
							"Configure Date            ----> 1\n"
							"Exit                      ----> 2\n"
							"Enter your choice here : ";


	const char *msg_rtc_time = "Enter time (xx:xx:xx) : ";


	const char *msg_rtc_date = "Enter date (xx/xx/xx) : ";


	const char *msg_conf = "Configuration successful\n";


	uint32_t cmd_addr;
	command_t *cmd;

	static int rtc_state = 0;
	int menu_code;

	RTC_TimeTypeDef time;
	RTC_DateTypeDef date;

#define time_config 0
#define date_config 0

	while(1)
	{

		// Wait for notification (Notify wait)
		xTaskNotifyWait(0, 0, NULL, portMAX_DELAY);

		// Print RTC
		xQueueSend(q_print, &msg_rtc1, portMAX_DELAY);
		show_time_date();
		xQueueSend(q_print, &msg_rtc2, portMAX_DELAY);


		while(curr_state != sMainMenu)
		{
			// Wait for command notification (Notify wait)
			xTaskNotifyWait(0, 0, &cmd_addr, portMAX_DELAY);
			cmd = (command_t*)cmd_addr;

			switch(curr_state)
			{
				case sRtcMenu:
				{
					if(cmd->len == 1)
					{
						menu_code = cmd->payload[0] - 48;
						switch(menu_code)
						{
						case 0:	// Time config
						curr_state = sRtcTimeConfig;
						xQueueSend(q_print, &msg_rtc_time, portMAX_DELAY);
						break;

						case 1:	// Date config
						curr_state = sRtcDateConfig;
						xQueueSend(q_print, &msg_rtc_date, portMAX_DELAY);
						break;

						case 2:	// Exit
						curr_state = sMainMenu;
						break;

						default:
							curr_state = sMainMenu;
							xQueueSend(q_print, &msg_inv, portMAX_DELAY);
						}

					}
					else
					{
						curr_state = sMainMenu;
						xQueueSend(q_print, &msg_inv, portMAX_DELAY);
					}
					break;
				}

				case sRtcTimeConfig:
				{
					// : get hh, mm, ss infor and configure RTC */
					switch(rtc_state)
					{
					case time_config:
					{
						int hh, mm, ss;
						if(sscanf((char*)cmd->payload, "%d:%d:%d", &hh, &mm, &ss) == 3)
						{
						    time.Hours   = (uint8_t)hh - 1;
						    time.Minutes = (uint8_t)mm;
						    time.Seconds = (uint8_t)ss;

						    HAL_RTC_SetTime(&hrtc, &time, RTC_FORMAT_BIN);
						    xQueueSend(q_print, &msg_conf, portMAX_DELAY);
						}
						else
						{
						    xQueueSend(q_print, &msg_inv, portMAX_DELAY);
						}

					    curr_state = sMainMenu;
					    rtc_state = 0;
					    break;
					}

					}
					break;
				}

				case sRtcDateConfig:
				{
					switch(rtc_state)
					{
					case date_config:
					{
						int dd, mo, yr;
						if(sscanf((char*)cmd->payload, "%d/%d/%d", &dd, &mo, &yr) == 3)
						{
						    date.Date = (uint8_t)dd;
						    date.Month = (uint8_t)mo;
						    date.Year = (uint8_t)yr;

						    HAL_RTC_SetDate(&hrtc, &date, RTC_FORMAT_BIN);
						    xQueueSend(q_print, &msg_conf, portMAX_DELAY);

						}
						else
						{
						    xQueueSend(q_print, &msg_inv, portMAX_DELAY);
						}

					    curr_state = sMainMenu;
					    rtc_state = 0;
					    break;
					}

					}

					break;
				}


			}

		}

		// Notify menu task to display main menu again
		xTaskNotify(handle_menu_task,0,eNoAction);

		}
}
