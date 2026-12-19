#include <stdio.h>

int main(void){
    char buf[10]; // Declare a buffer of 10 characters
    char *ptr = buf; // Pointer to the start of the buffer

    *(ptr + 10) = 'A';
    char ptr_past_end = *(ptr + 10); // Accessing one-past-the-end of the buffer (undefined behavior)
    printf("%c\n", ptr_past_end);
    return 0;
}