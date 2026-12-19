#include <stdio.h>

int main(void){
    char buf[10]; // Declare a buffer of 10 characters
    char *ptr = buf; // Pointer to the start of the buffer

    char ptr_past_end = *(ptr + 10); // Accessing one-past-the-end of the buffer (undefined behavior)
    return 0;
}