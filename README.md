# Dynamic Sensor Monitoring System

A menu-driven C application that manages sensor records using structures, pointers and dynamic memory allocation.

## Project Overview

This project demonstrates how to build a dynamically allocated sensor database using C programming.

Users can register sensors, store sensor readings, calculate average temperature, update individual sensor records and expand the database dynamically.

## Features

- Dynamic sensor registration using `calloc()`
- Sensor information management using structures
- Nested structures for sensor location
- Display sensor records using pointer arithmetic
- Average temperature calculation
- Update sensor temperature using sensor ID
- Expand database using `realloc()`
- Safe memory management using `free()`

## Technologies

- Language: C
- Compiler: GCC
- Platform: Linux / Ubuntu
- Libraries: stdio.h, stdlib.h, string.h

## Project Structure

```text
dynamic-sensor-monitoring-system/
├── src/
│   └── dynamic_sensor_monitor.c
├── README.md
├── .gitignore
└── LICENSE
```

## Compilation

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic src/dynamic_sensor_monitor.c -o sensor_monitor
```

## Execution

```bash
./sensor_monitor
```

## C Concepts Demonstrated

1. Structures and typedef
2. Nested structures
3. Structure pointers and arrow operator
4. Pointer arithmetic
5. Functions and parameter passing
6. Dynamic memory allocation
7. malloc(), calloc(), realloc() and free()
8. Memory management and error handling

## Learning Outcome

Developed practical understanding of memory management, pointers, structures and modular programming through an integrated C application.

**Project:** Embedded C Learning Project
