#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

const uint LED_PINS[] = {1,2,3,4};
const uint NUM_LEDS = 4;

#define BUTTON_PIN 5

bool playing = false;

uint SLEEP_TIME_MS = 500; // Adjustable step time

bool handle_button_press() {
    static bool last_state = true;  // HIGH = not pressed
    bool current_state = gpio_get(BUTTON_PIN);
    bool toggled = false;

    if (last_state == true && current_state == false) {
        sleep_ms(20);  // debounce - adjust if laggy
        if (gpio_get(BUTTON_PIN) == false) {
            playing = !playing;
            toggled = true;
        }
    }
    last_state = current_state;
    return toggled;
}

int main() {

    // init io
    stdio_init_all();

    // init button
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    // init all LEDS
    for (int i = 0; i < NUM_LEDS; i++) {
        gpio_init(LED_PINS[i]);
        gpio_set_dir(LED_PINS[i], GPIO_OUT);
    }

    // init adc
    adc_init();
    adc_gpio_init(26);
    adc_select_input(0);

    int step = 0;

    while (true) {
        handle_button_press();

        if (playing) {
            // Turn on the current LED
            gpio_put(LED_PINS[step], true);
            sleep_ms(SLEEP_TIME_MS);
            // Turn off the current LED
            gpio_put(LED_PINS[step], false);

            // Move to the next step
            step = (step + 1) % NUM_LEDS;
        } else {
            sleep_ms(5);  // Idle polling rate (ms)
            uint16_t raw = adc_read();
            printf("ADC Value: %d\n", raw);
            sleep_ms(200); // slower enough to not flood console
        }
    }
}
