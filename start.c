#include "include/system.h"

// Specify that main is defined externally
extern int main(void);

// Global entry point
void _start(void){


    // Align stack to 16 bytes as required by System V ABI
    asm volatile(
        "andq $-16, %rsp"
    );

    // Run main and return it's return code
    int return_code = main();

    // Print a newline character before terminating as the shell expects this
    sys_write("\n", STDOUT);

    // call exit syscall with main return code
    sys_exit(return_code);
}