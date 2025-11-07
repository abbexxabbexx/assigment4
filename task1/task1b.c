#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <stdint.h>

#define LED0   0
#define BTN_ON 1
#define BTN_OFF 2

// SIO o offsets
#define SIO_BASE        0xD0000000u
#define GPIO_IN_OFFS    0x004u
#define GPIO_SET_OFFS   0x014u
#define GPIO_CLR_OFFS   0x018u

#define REG32(a)        (*(volatile uint32_t*)(a))
#define SIO(off)        REG32(SIO_BASE + (off))

int main(void) {
    stdio_init_all();

    // init and direction
    gpio_init(LED0);
    gpio_set_dir(LED0, true);

    gpio_init(BTN_ON);
    gpio_set_dir(BTN_ON, false);
    gpio_pull_up(BTN_ON);

    gpio_init(BTN_OFF);
    gpio_set_dir(BTN_OFF, false);
    gpio_pull_up(BTN_OFF);

    const uint32_t LED0_MASK   = 1u << LED0;
    const uint32_t BTN_ON_MASK  = 1u << BTN_ON;
    const uint32_t BTN_OFF_MASK = 1u << BTN_OFF;

    while (true) {
        uint32_t in = SIO(GPIO_IN_OFFS);
        bool on_pressed  = (in & BTN_ON_MASK)  == 0;
        bool off_pressed = (in & BTN_OFF_MASK) == 0;

        if (on_pressed && !off_pressed) {
            SIO(GPIO_SET_OFFS) = LED0_MASK; // on
        } else if (off_pressed && !on_pressed) {
            SIO(GPIO_CLR_OFFS) = LED0_MASK; // off
        }
        tight_loop_contents();
    }
}
