#include "system.h"

void sys_exit(unsigned int code){

    register long rax asm("rax") = SYS_EXIT;
    register long rdi asm("rdi") = code;

    asm volatile(
        "syscall"
        :
        : "r"(rax), "r"(rdi)
        :"rcx", "r11", "memory"
    );
}

int sys_write(const char *data, const unsigned int file){

    // Check if the string is valid
    if(data == NULL){
        goto error;
    }

    // Handle the case where the input array contains only '\0'
    if(data[0] == '\0'){
        return 0;
    }

    // Find the length of the string
    const char *p = data;
    while (*p++) {}
    int len = p - data - 1;

    if(len > 0){
        register long rax  asm("rax") = SYS_WRITE;
        register long rdi  asm("rdi") = file;
        register const char *rsi asm("rsi") = data;
        register long rdx  asm("rdx") = len;
        
        asm volatile(
            "syscall"
            :
            : "r"(rax), "r"(rdi), "r"(rsi), "r"(rdx)
            : "rcx", "r11", "memory"
        );
        return len;
    }
    return 0;

    // If there is an error
    error:
    return -1;
}