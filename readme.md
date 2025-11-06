# printf Implementation without C standard Library

This project is for personal learning regarding the implementation of syscalls, variadic functions, and printf all without linking the C standard library. 

This project currently only compiles for x86-64 based Linux operating systems. 

## Project Structure

### start.c

A side effect of not linking the C standard library is that the program entry point symbol ***_start*** is no longer defined. Because of this we must implement this entry point ourselves. This entry point externally defines and calls the *main()* function, and then gracefully exits by calling the *exit* system call with the return value of main.

The start symbol also ensure that the process stack is aligned to 16 bytes before calling the main function. This is a requirement to be able to use variadic function calls, as the stack is expected to be aligned correctly for traversal and argument retrieval.

### system.c

Custom implementation of the required system calls. Currently only the *write* and *exit* calls have been implemented.

### out.c

Custom *print* and *printf* implementation. within this file there is also a large collection of helper functions used for various conversions between strings, floats, and integers.

## Functionality 

Currently implemented format specifiers for printf:
- Integers: 
    - %d
    - %u
    - %i

- Floats: length specifier can be provided to limit print length 
    - %f
    - %.f 

- String:
    - %s
