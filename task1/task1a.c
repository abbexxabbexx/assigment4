#include "pico/stdlib.h"
#include "hardware/gpio.h"

#define LED0   0
#define BTN_ON 1
#define BTN_OFF 2

int main(void) {
    stdio_init_all();

    gpio_init(LED0);
    gpio_set_dir(LED0, true);
    gpio_put(LED0, 0);

    gpio_init(BTN_ON);
    gpio_set_dir(BTN_ON, false);
    gpio_pull_up(BTN_ON);  // low

    gpio_init(BTN_OFF);
    gpio_set_dir(BTN_OFF, false);
    gpio_pull_up(BTN_OFF); // low

    while (true) {
        bool on_pressed  = (gpio_get(BTN_ON)  == 0);
        bool off_pressed = (gpio_get(BTN_OFF) == 0);

        if (on_pressed && !off_pressed) {
            gpio_put(LED0, 1);
        } else if (off_pressed && !on_pressed) {
            gpio_put(LED0, 0);
        }
        sleep_ms(1); // liten paus
    }
}
