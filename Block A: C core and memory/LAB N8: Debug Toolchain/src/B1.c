#include <stdio.h>
#include <limits.h>
#include <stdlib.h>

int main(void){
    unsigned int *heap_variable = (unsigned int *)malloc(sizeof(unsigned int)); // Allocate memory on the heap

    if(heap_variable == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1; // Exit if memory allocation fails
    }
    *(heap_variable + 4) = 42;

    printf("%u\n", *(heap_variable + 4));
    return 0;
}