#ifndef SYS_CUSTOM
#define SYS_CUSTOM

// Define NULL
#define NULL ((void *)0)

enum syscall{
    SYS_READ    = 0,
    SYS_WRITE   = 1, 
    SYS_OPEN    = 2,
    SYS_CLOSE   = 3,
    SYS_EXIT    = 60,
};

enum fd{
    STDIN   = 0,
    STDOUT  = 1,
    STDERR  = 2,
};

void sys_exit(unsigned int code);
int sys_write(const char *data, const unsigned int file);

#endif