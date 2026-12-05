# Nano-sensor Simulation

A small C program that simulates impedance-based nano-sensing using complex numbers.
It compares impedance before and after a target binds and reports whether it is detected.

## Run
gcc nanosensor.c -o nanosensor -lm
./nanosensor
(On Windows, run: nanosensor.exe)

## Sample input
Rs = 100, Rct before = 1000, Rct after = 2000, C = 1 (microfarad), threshold = 10
Result: target detected (90.9% change)

Note: values are assumed, not experimental.
