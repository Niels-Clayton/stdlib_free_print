#ifndef SYS_OUT
#define SYS_OUT

#include "system.h"

#define PRINTF_BUF_LEN          24          // Internal buffer length
#define FORMAT_DELIMITER        '%'           // Format delimiter for printf

// Output file descriptor for writing
static unsigned int OUTPUT_FILE_DESCRIPTOR = STDOUT;

// Print functions
int print(const char* str);
int printf(const char* str, ...);

// Select a different output file location
void set_output_file(const unsigned int file);

#endif