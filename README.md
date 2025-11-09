We copied CMakeLists.txt, pico_sdk_import.cmake and used these filles for all tasks

Task1:
In a the led was controlled with Pico SDK functions gpio_get, gpio_put to read the buttons and turn the led off or on.

In b we did same but this time instead of SDk functions we used hardware addresses of the SIO, GPIO_IN_OFFS for reading 
the button, GPIO_SET_OFFS to turn the led on and GPIO_CLR_OFFS to turn it off.

C was same as b but we added another LED on GP6 so bothe leds turn on andd off using LED_MASK to set them together. 

Task2:
Built a binary counter using 4 leds on GP1-4. the leds show numbers from 0000 to 1111 (0 to 15).
We used a func call show_counter(uint8_t v) to convert the numbers from the counter to binary.T
he interrupt func gpio_btn_isr run when a button is pressed, first it check of which button was 
pressep if its the increase one on GO5 or the decrease one on GP6 and then updte the counter.
in main leds and button are set up, interupt are enabled so the counter updates. So the counter start at 0
when a button is pressed it update the counter then the leds. if the counter are at 15 and the increase button
was pressed nothing will happen, same for 0 and the other button

Task3:
This is almost same as task2 but instead of using buttons to change the counter, we used a timer interrupt to 
change the counter automatic every sec. The func timer_cb used to increase the counter by 1 every sec until it reach 15 (1111).
The button on GP0 is used to reset the counter back to 0 with gpio_btn_isr func. After reseting the counter start count up again from 0 automatically.

