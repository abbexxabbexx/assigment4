cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)

project(lab4_task1 C CXX)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
pico_sdk_init()

add_executable(task1a task1a.c)
target_link_libraries(task1a pico_stdlib hardware_gpio)
pico_enable_stdio_usb(task1a 1)
pico_add_extra_outputs(task1a)

add_executable(task1b task1b.c)
target_link_libraries(task1b pico_stdlib hardware_gpio)
pico_enable_stdio_usb(task1b 1)
pico_add_extra_outputs(task1b)

add_executable(task1c task1c.c)
target_link_libraries(task1c pico_stdlib hardware_gpio)
pico_enable_stdio_usb(task1c 1)
pico_add_extra_outputs(task1c)

