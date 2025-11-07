#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <stdint.h>

#define LED0 1
#define LED1 2
#define LED2 3
#define LED3 4

#define BTN_INC 5
#define BTN_DEC 6  // defs

static volatile uint8_t counter = 0;   // 0-15 counter

static inline void show_counter(uint8_t v) {
    gpio_put(LED0, (v >> 0) & 1);
    gpio_put(LED1, (v >> 1) & 1);
    gpio_put(LED2, (v >> 2) & 1);
    gpio_put(LED3, (v >> 3) & 1);
}
//activ when button pressed,
static void gpio_btn_isr(uint gpio, uint32_t events) {
    // kollar om dec lr inc knapp tryckt
    if ((events & GPIO_IRQ_EDGE_FALL) == 0) return;

    if (gpio == BTN_INC) {
        if (counter < 15) counter++;
    } else if (gpio == BTN_DEC) {
        if (counter > 0)  counter--;
    }
    // reflect the new value on leds
    show_counter(counter);
}

int main(void) {
    stdio_init_all();

    // leds as outputs
    gpio_init(LED0); gpio_set_dir(LED0, true);
    gpio_init(LED1); gpio_set_dir(LED1, true);
    gpio_init(LED2); gpio_set_dir(LED2, true);
    gpio_init(LED3); gpio_set_dir(LED3, true);
    show_counter(counter); // start at 0

    // buttons as inputs, active low
    gpio_init(BTN_INC); gpio_set_dir(BTN_INC, false); gpio_pull_up(BTN_INC);
    gpio_init(BTN_DEC); gpio_set_dir(BTN_DEC, false); gpio_pull_up(BTN_DEC);

    // 1, hittar tryck aka falling edge interupt, high -> low
    gpio_set_irq_enabled_with_callback(BTN_INC, GPIO_IRQ_EDGE_FALL, true, &gpio_btn_isr);
    gpio_set_irq_enabled(BTN_DEC, GPIO_IRQ_EDGE_FALL, true);

//main loop
    while (true) {
        show_counter(counter);
        tight_loop_contents();
    }
}
