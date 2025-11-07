cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)

project(lab4_task2 C CXX)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
pico_sdk_init()

add_executable(task2 task2.c)
target_link_libraries(task2 pico_stdlib hardware_gpio)
pico_enable_stdio_usb(task2 1)
pico_enable_stdio_uart(task2 0)
pico_add_extra_outputs(task2)
