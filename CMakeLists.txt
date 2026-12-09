cmake_minimum_required(VERSION 3.20)
project(DriveEasy C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(DriveEasy
        main.c
        menus.c
        vehicles.c
        input.c
        errors.c
        customers.c
        rentals.c
        files.c
)
