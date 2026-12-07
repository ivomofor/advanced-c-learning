Advanced Embedded C Learning

A practical, step by step learning project focused on advanced C programming techniques used in embedded systems and firmware development.

The project uses small, focused C programs to explore programming concepts, demonstrate common pitfalls, and develop reliable embedded software design practices
.
Compilation

Demonstration programs are compiled individually using strict compiler warnings:

gcc -std=c2x -Wall -Wextra -Wpedantic \
    -Wconversion -Wsign-conversion -g \
    example.c -o example

Run a compiled program:

./example

Hardware and Simulation

Many demonstrations in this repository are host-side simulations compiled and executed on Ubuntu.

Successful compilation and simulation do not establish that code works on physical hardware. Hardware specific behaviour must be verified separately on the target microcontroller.

Long term goal: Develop the C programming, firmware architecture, debugging, and real time systems skills required for professional embedded software development.
