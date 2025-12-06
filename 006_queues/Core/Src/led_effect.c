/*
 * led_effect.c
 *
 *  Created on: Oct 21, 2025
 *      Author: ASA
 *
 *
 * 		This file contains functions to control LED effects using a FreeRTOS software timer.
 * 		Each effect function is called periodically by the timer callback.
 *
 */

#include "main.h"

// Helper functions to turn on/off all LEDs
void turn_on_all_leds(void);
void turn_off_all_leds(void);

// Stop the LED timer
void led_effect_stop(void)
{
	xTimerStop(handle_led_timer,portMAX_DELAY);
}

// Store the currently selected LED effect (0 = no effect)
static int current_effect = 0;

// Set a new LED effect and restart the timer
void led_effect(int n)
{
	current_effect = n;								// Update current effect
	led_effect_stop();								// Stop timer before changing effect
	xTimerStart(handle_led_timer, portMAX_DELAY);	// Restart timer
}

// Return the current LED effect number
int get_current_effect(void)
{
    return current_effect;
}

/**
 * @brief LED effect 1: Toggle all LEDs on/off
 */
void led_effect_1(void)
{
	static int flag=1;  // Static keep previous state between calls

	flag ^= 1; // Toggle state

	if(flag)
	{
		turn_off_all_leds();
	}
	else
	{
		turn_on_all_leds();
	}
}

/**
 * @brief LED effect 2: Sequentially turn on each LED one by one
 */
void led_effect_2(void)
{
	static int count = 0;
	turn_off_all_leds();			// Turn off all LEDs before lighting one

	switch(count)
	{
	    case 0:
	    	HAL_GPIO_WritePin(GPIOC, LD1_Pin, GPIO_PIN_SET);
	    	break;
	    case 1:
	    	HAL_GPIO_WritePin(GPIOC, LD2_Pin, GPIO_PIN_SET);
	    	break;
	    case 2:
	    	HAL_GPIO_WritePin(GPIOC, LD3_Pin, GPIO_PIN_SET);
	    	break;
	    case 3:
	    	HAL_GPIO_WritePin(GPIOC, LD4_Pin, GPIO_PIN_SET);
	    	break;
	}
	count = (count + 1) % 4;		// Cycle back to first LED after the last one
}

/**
 * @brief LED effect 3: Sequentially turn on each LED, then turn off all
 */
void led_effect_3(void)
{
	static int count = 0;

	switch(count)
	{
	    case 0:
	    	HAL_GPIO_WritePin(GPIOC, LD1_Pin, GPIO_PIN_SET);
	    	break;
	    case 1:
	    	HAL_GPIO_WritePin(GPIOC, LD2_Pin, GPIO_PIN_SET);
	    	break;
	    case 2:
	    	HAL_GPIO_WritePin(GPIOC, LD3_Pin, GPIO_PIN_SET);
	    	break;
	    case 3:
	    	HAL_GPIO_WritePin(GPIOC, LD4_Pin, GPIO_PIN_SET);
	    	break;
	    case 4:
	    	turn_off_all_leds();
	    	break;
	}
	count = (count + 1) % 5;		// Cycle back to first LED after the last one
}

/**
 * @brief LED effect 4: Non-linear sequence (1-4-2-3)
 */
void led_effect_4(void)
{
	static int count = 0;
	turn_off_all_leds();

	switch(count)
	{
	    case 0:
	    	HAL_GPIO_WritePin(GPIOC, LD1_Pin, GPIO_PIN_SET);
	    	break;
	    case 1:
	    	HAL_GPIO_WritePin(GPIOC, LD4_Pin, GPIO_PIN_SET);
	    	break;
	    case 2:
	    	HAL_GPIO_WritePin(GPIOC, LD2_Pin, GPIO_PIN_SET);
	    	break;
	    case 3:
	    	HAL_GPIO_WritePin(GPIOC, LD3_Pin, GPIO_PIN_SET);
	    	break;
	}
	count = (count + 1) % 4;		// Cycle back to first LED after the last one
}

/**
 * @brief Turn on all LEDs
 */
void turn_on_all_leds(void)
{
	HAL_GPIO_WritePin(GPIOC, LD1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOC, LD2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOC, LD3_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOC, LD4_Pin, GPIO_PIN_SET);
}

/**
 * @brief Turn off all LEDs
 */
void turn_off_all_leds(void)
{
	HAL_GPIO_WritePin(GPIOC, LD1_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOC, LD2_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOC, LD3_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOC, LD4_Pin, GPIO_PIN_RESET);
}


