#include <stdarg.h>
#include "out.h"


// Helper for pow alternative for just powers of 10
static float fast_pow10(int n) {
    float result = 1.0f;
    while (n-- > 0)
        result *= 10.0f;
    return result;
}

// Reverses a string 'str' of length 'len' 
static int reverse(char* str, int len) 
{ 
    // Check to see if buffer is valid
    if(str == NULL){
        goto error; 
    }

    int i = 0, j = len - 1, temp; 
    while (i < j) { 
        temp = str[i]; 
        str[i] = str[j]; 
        str[j] = temp; 
        i++; 
        j--; 
    } 

    return 1;
    error:
    return -1;
}

// Helper function to convert int to strings
static int int_to_str(int val, char* buf, int len){
    
    // Check to see if buffer is valid
    if(buf == NULL){
        goto error; 
    }

    int index = 0, is_negative = 0; 

    // Handle if input is 0
    if(val == 0){
        buf[index++] = '0';
    }

    // Handle negatives by inverting and tracking the sign
    else if(val < 0){
        is_negative = 1;
        val = -val;
    }
    
    while (val) { 
        buf[index++] = (val % 10) + '0'; 
        val = val / 10; 
    }
    
    // Add the negative sign if needed
    if(is_negative){
        buf[index++] = '-';
    }

    // If number of digits required is more, then 
    // add empty spaces at the beginning 
    while (index < len) 
        buf[index++] = ' '; 

    reverse(buf, index); 
    buf[index] = '\0'; 
    return index; 

    error:
    return -1;
}

// Helper function to convert int to strings
static int long_to_str(long long val, char* buf, int len){
    
    // Check to see if buffer is valid
    if(buf == NULL){
        goto error; 
    }

    int index = 0, is_negative = 0; 

    // Handle if input is 0
    if(val == 0){
        buf[index++] = '0';
    }

    // Handle negatives by inverting and tracking the sign
    else if(val < 0){
        is_negative = 1;
        val = -val;
    }
    
    while (val) { 
        buf[index++] = (val % 10) + '0'; 
        val = val / 10; 
    }
    
    // Add the negative sign if needed
    if(is_negative){
        buf[index++] = '-';
    }

    // If number of digits required is more, then 
    // add empty spaces at the beginning 
    while (index < len) 
        buf[index++] = ' '; 

    reverse(buf, index); 
    buf[index] = '\0'; 
    return index; 

    error:
    return -1;
}

// Converts a floating-point/double number to a string. 
static void ftoa(float val, char* buf, int afterpoint) 
{ 
    // Extract integer part 
    int ipart = (int)val; 

    // Extract floating part 
    float fpart = val - (float)ipart; 

    // convert integer part to string 
    long long i = long_to_str(ipart, buf, 0); 

    // check for display option after point 
    if (afterpoint != 0) { 
        buf[i] = '.'; // add dot 

        // Get the value of fraction part upto given no. 
        // of points after dot. The third parameter 
        // is needed to handle cases like 233.007 
        fpart = fpart * fast_pow10(afterpoint); 

        long_to_str((long long)fpart, buf + i + 1, afterpoint); 
    } 
}


static int str_to_int(const char* str){

    // Check to see if buffer is valid
    if(str == NULL){
        goto error; 
    }

    int value = 0, sign = 1;
    for(int i = 0; str[i] != '\0'; i++){
        // Check if the character is a digit
        if(str[i] >= '0' && str[i] <= '9'){
           value = (value * 10) + (str[i] - '0'); 
        }

        else if(str[i] == '-'){
            sign = sign * -1;
        }

        else goto error;
    }

    return value * sign;

    error:
    return 0;
}


int print(const char* str){
    return sys_write(str, OUTPUT_FILE_DESCRIPTOR);
}


int printf(const char* str, ...){

    // Check to see if buffer is valid
    if(str == NULL){
        goto error; 
    }

    va_list args;
    va_start(args, str);

    char buf[PRINTF_BUF_LEN]; // char array for tokens to be written into.
    int buf_index = 0;        // index of where in the token buffer we have written until

    // parsing the formatted string
    for (int i = 0; str[i] != '\0'; i++) {
        // Read through the input string, copying it into the token buffer. 
        // When you encounter \0 or % print the content of the token buffer 
        // Then process the argument, place the result into the token buffer, and print.

        // Move from the input string into the token string
        buf[buf_index++] = str[i];

        // If the next character terminates, formats or would go beyond the buffer length, print the current token content
        if(str[i + 1] == '%' || str[i + 1] == '\0' || buf_index == PRINTF_BUF_LEN){
            
            // Terminate the buffer
            buf[buf_index] = '\0';
            buf_index = 0;
            print(buf);
        }

        // If the current character is a format specifier, parse the specifier string
        if(str[i] == FORMAT_DELIMITER){

            int token_complete = 0; // Flag for when reading the token is complete
            int decimal = -1;        // Index of any decimal point found in the format string
            int token_index;        // Index refrenced from the start of the format string

            // Begin reading in the specifier
            for(token_index = 0; token_complete == 0; token_index++){
                
                // Read in the next character 
                buf[token_index] = str[i + token_index + 1];

                // check if current index is a known specifier
                switch(buf[token_index]){

                    case 'd':                           // Handle int
                    case 'i':
                    int int_value = va_arg(args, int);
                    int_to_str(int_value, buf, 0);
                    print(buf);

                    token_complete = 1;
                    break;

                    
                    case 'f':                           // Handle Float
                    double float_value = va_arg(args, double);
                    int precision = 8;

                    // Check if a length specifier was provided
                    if(decimal != -1){
                        // Extract the portion after the point
                        if(decimal < token_index){
                            buf[token_index] = '\0';        // Terminate the percision string
                            precision = str_to_int(buf + decimal + 1);
                        }
                    }

                    ftoa((float)float_value, buf, precision);
                    print(buf);
                    token_complete = 1;
                    break;

                    
                    case 's':                           // Handle string
                    // Retreve the input argument
                    char* string = va_arg(args, char*);
                    print(string);

                    token_complete = 1;
                    break;

                    
                    case '.':                           // Track the position of the decimal point if present
                    decimal = token_index;
                    break;

                    
                    case '\0':                          // Handle if the string ends before the token is complete
                    print("|null terminator|");

                    token_complete = 1;     
                    break;

                    
                    default:                            // Default case. 
                    if(!(buf[token_index] >= '0' && buf[token_index] <= '9'))
                        // If the token contains characters that are not allowed, stop reading.
                        goto incorrect_specifier;
                }
            }
 
            buf_index = 0;          // Reset the buffer index
            i = i + token_index;    // Incrememnt the input string reading index to past the format string

            incorrect_specifier:
            // Place the '%' back in the buffer and continue if the token was never completed
            if(!token_complete){
                buf[buf_index - 1] = '%';
            }
        }
    }

    // ending traversal
    va_end(args);
    return 0;

    // If there is an error
    error:
    va_end(args);
    return -1;
}


void set_output_file(const unsigned int file){
    OUTPUT_FILE_DESCRIPTOR = file;
    return;
}