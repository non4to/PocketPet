#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "driver/gpio.h"
#include "hal/gpio_types.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"

#define L_RED 3
#define L_YELLOW 4
#define L_GREEN 5
#define L_BLUE 6
#define L_WHITE 7
#define GPIO_OUTPUT_PINS ((1ULL << L_RED)  | (1ULL << L_YELLOW) | (1ULL << L_GREEN)| (1ULL << L_WHITE) | (1ULL << L_BLUE))

#define BUTTON 10
#define GPIO_INPUT_PINS ((1ULL<<BUTTON))

typedef struct Button {
	int pin;
	int event;
	float debounceDelay;
	volatile int64_t buttonInterruptTime;
} Button;

Button b = {
	.pin = BUTTON,
	.event = 0,
	.debounceDelay = 50000,
	.buttonInterruptTime = 0
};

float current_time() {
	return esp_timer_get_time() / 1000.0;
}

int currentPattern = 1;

static void IRAM_ATTR button_isr_handler(void *arg)
{
    b.event = 1;
	b.buttonInterruptTime = esp_timer_get_time();
}

int button_pressed(Button *b) { 
	if ((b->event == 1)&&((esp_timer_get_time() - b->buttonInterruptTime) > b->debounceDelay)) { // if timer is bigger than minimum delay
		b->event=0;
		if (gpio_get_level(b->pin) == 0) {
			return 1;
		}
	}
	return 0;
}

void setup_config(void) {
	gpio_config_t ledsConfigs = {
		.mode = GPIO_MODE_OUTPUT,
		.pull_down_en = GPIO_PULLDOWN_DISABLE,
		.pull_up_en = GPIO_PULLUP_DISABLE,
		.intr_type = GPIO_INTR_DISABLE,
		.pin_bit_mask = GPIO_OUTPUT_PINS
	};
	gpio_config(&ledsConfigs);
	gpio_set_level(L_RED, 0);
	gpio_set_level(L_YELLOW, 0);
	gpio_set_level(L_GREEN, 0);
	gpio_set_level(L_WHITE, 0);
	gpio_set_level(L_BLUE, 0);

	gpio_config_t buttonConfigs = {
		.mode = GPIO_MODE_INPUT,
		.pull_down_en = GPIO_PULLDOWN_DISABLE,
		.pull_up_en = GPIO_PULLUP_ENABLE,
		.intr_type = GPIO_INTR_NEGEDGE, // it works! but this is needed if i want to change patterns while one is happening! interruption! and its negedge because im using a pullup!
		.pin_bit_mask = GPIO_INPUT_PINS
	};
	gpio_config(&buttonConfigs);
	gpio_install_isr_service(0);
	gpio_isr_handler_add(BUTTON, button_isr_handler, NULL);
}

int change_pattern(int currentPattern) {
	currentPattern ++;
	if (currentPattern>3) currentPattern=1;
	return currentPattern;
}

int wait_and_verify(float time2wait, Button *b) {
	int step = 5;
	for (int i=0; i<time2wait; i+=step) {
		vTaskDelay(pdMS_TO_TICKS(step));
		if (button_pressed(b)==1) {
			currentPattern = change_pattern(currentPattern);
			return 1;
		}
	}
	return 0;
}

void set_leds(int red, int yellow, int green, int blue, int white) {
	gpio_set_level(L_RED, red);
	gpio_set_level(L_YELLOW, yellow);
	gpio_set_level(L_GREEN, green);
	gpio_set_level(L_BLUE, blue);
	gpio_set_level(L_WHITE, white);
}

void pattern1(Button *b) {
	set_leds(1,0,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,1,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,1,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,0,1,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,0,0,1);
	if (wait_and_verify(200, b)) return;
}

void pattern2(Button *b) {
	set_leds(1,1,1,1,1);
	if (wait_and_verify(350, b)) return;
	set_leds(0,0,0,0,0);
	if (wait_and_verify(350, b)) return;
}

void pattern3(Button *b) {
	set_leds(1,0,0,0,1);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,1,1,0);
	if (wait_and_verify(200, b)) return;
	set_leds(1,0,0,0,1);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,1,1,0);
	if (wait_and_verify(200, b)) return;
	
	set_leds(0,1,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,1,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,0,0,0);
	if (wait_and_verify(200, b)) return;
	
	set_leds(0,0,1,0,1);
	if (wait_and_verify(200, b)) return;
	set_leds(1,0,0,1,0);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,1,0,1);
	if (wait_and_verify(200, b)) return;
	set_leds(1,0,0,1,0);
	if (wait_and_verify(200, b)) return;
	
	set_leds(0,1,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(1,0,1,1,1);
	if (wait_and_verify(200, b)) return;
	set_leds(0,1,0,0,0);
	if (wait_and_verify(200, b)) return;
	set_leds(1,0,1,1,1);
	if (wait_and_verify(200, b)) return;
	set_leds(0,0,0,0,0);
	if (wait_and_verify(200, b)) return;
	
}

void app_main(void)
{
	setup_config();
	while (1) {
		switch (currentPattern) {
			case 1: 
				pattern1(&b);
				break;
			case 2: 
				pattern2(&b);
				break;
			case 3: 
				pattern3(&b);
				break;
		}
	}	
}
