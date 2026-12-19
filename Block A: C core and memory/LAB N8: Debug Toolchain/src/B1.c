#include <stdio.h>
#include <limits.h>

int main(void){
    unsigned int *heap_variable = (unsigned int *)malloc(sizeof(unsigned int)); // Allocate memory on the heap

    if(heap_variable == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1; // Exit if memory allocation fails
    }

    *heap_variable = UINT_MAX + 4; // Assign a value to the allocated memory
    return 0;
}