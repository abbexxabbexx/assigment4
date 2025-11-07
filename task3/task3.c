#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "pico/time.h"
#include <stdint.h>

// defiinition
#define LED0 1
#define LED1 2
#define LED2 3
#define LED3 4

// def
#define BTN_RST 0

// def
#ifndef LED_ACTIVE_HIGH
#define LED_ACTIVE_HIGH 1
#endif

static volatile uint8_t counter = 0;   // counter

//turn off or on led
static inline void put_led(uint pin, bool bit_on) {
#if LED_ACTIVE_HIGH
    gpio_put(pin, bit_on);   
#else
    gpio_put(pin, !bit_on);
#endif
}

// makes num into bits
static inline void show_counter(uint8_t v) {
    put_led(LED0, (v >> 0) & 1);
    put_led(LED1, (v >> 1) & 1);
    put_led(LED2, (v >> 2) & 1);
    put_led(LED3, (v >> 3) & 1);
}

// counter, increasea with 1 until 15
static bool timer_cb(repeating_timer_t *t) {
    // only increase if not max
    if (counter < 15) {
        counter++;
        show_counter(counter);
    }
    return true;
}

// this is a interputt func thT start aouto
// if puttom = countrt bCK TO 0 
static void gpio_btn_isr(uint gpio, uint32_t events) {
    if (gpio != BTN_RST) return;
    if ((events & GPIO_IRQ_EDGE_FALL) == 0) return;
    counter = 0;
    show_counter(counter);
}

int main(void) {
    stdio_init_all();

    // LEDs = OUTPUT
    gpio_init(LED0); gpio_set_dir(LED0, true);
    gpio_init(LED1); gpio_set_dir(LED1, true);
    gpio_init(LED2); gpio_set_dir(LED2, true);
    gpio_init(LED3); gpio_set_dir(LED3, true);
    show_counter(counter); // start, 0000

    // PUTOOM = input 
    // puttm = high when press =  low 
    
    gpio_init(BTN_RST);
    gpio_set_dir(BTN_RST, false);
    gpio_pull_up(BTN_RST);

    // run gpio_btn_isr when te button is preesed
    gpio_set_irq_enabled_with_callback(BTN_RST, GPIO_IRQ_EDGE_FALL, true, &gpio_btn_isr);

    // timer interupt
    static repeating_timer_t timer;
    add_repeating_timer_ms(1000, timer_cb, NULL, &timer);

// loop
    while (true) {
        tight_loop_contents(); 
    }
}
