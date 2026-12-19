#include <stdio.h>
#include <stdlib.h>

int main(void){
    volatile int *heap_variable = malloc(sizeof(int)); // Allocate memory on the heap
    if(heap_variable == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1; // Exit if memory allocation fails
    }
    *heap_variable = 4; // Assign a value to the allocated memory

    free(heap_variable); // Free the allocated memory

    *heap_variable = 8; // Assign a new value to the freed memory (undefined behavior) 
    return 0;
}