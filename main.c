#include "include/out.h"


int main(void){

    float test_float = 51.73;
    int test_int = 12345;
    char* test_string = "abcdefghijklmnopqrstuvwxyz0123456789-abcdefghijklmnopqrstuvwxyz0123456789-"
                        "abcdefghijklmnopqrstuvwxyz0123456789-abcdefghijklmnopqrstuvwxyz0123456789-"
                        "abcdefghijklmnopqrstuvwxyz0123456789-abcdefghijklmnopqrstuvwxyz0123456789-"
                        "abcdefghijklmnopqrstuvwxyz0123456789-abcdefghijklmnopqrstuvwxyz0123456789-";

    int len = printf("Test float: %.3f\n"
                      "Test int: %d\n"
                      "Test String: %s", 
                      test_float,
                      test_int,
                      test_string);

    return (len >= 0) ? 0 : 1;
}