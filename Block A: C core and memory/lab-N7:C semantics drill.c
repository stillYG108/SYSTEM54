#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>

int main(void){
    /* =====================================================================
     * 1. SCALED ARITHMETIC & 2. POINTER DIFFERENCE
     * ===================================================================== */
    printf("--- 1. Scaled Arithmetic & 2. Pointer Difference ---\n");

    int arr[10]={1,2,3,4,5,6,7,8,9,10};
    int *ptr1 = arr; // decays to the arr[0]
    int *ptrnext = ptr1 + 1; // advances to the next element 1 * sizeof(int)

    printf("ptr start address=%p | value = %d\n", (void *)ptr1,*ptr1);
    printf("ptr next  address=%p | value = %d\n", (void *)ptrnext,*ptrnext);
    
    // ptrdiff_t is the signed integer type returned by subtracting two pointers
    ptrdiff_t diff = ptr1 + 4 - ptr1; // subtracting two pointers gives the number of elements between them
    printf("ptrdiff_t diff = %td\n", diff);

    /* =====================================================================
     * 3. SIZEOF OF AN ARRAY VS A POINTER TO IT
     * ===================================================================== */
    printf("--- 3. sizeof(array) vs sizeof(pointer) ---\n");
    // 'arr' does NOT decay to a pointer when used as the operand of sizeof
    printf("sizeof(arr) = %zu\n", sizeof(arr)); // 10 * sizeof(int)
    printf("sizeof(ptr1) = %zu\n", sizeof(ptr1)); // sizeof(int)
    
    /* =====================================================================
     * 4. POINTER-TO-ARRAY VS ARRAY-OF-POINTERS
     * ===================================================================== */
    printf("--- 4. Pointer-to-Array vs Array-of-Pointers ---\n");
    
    // A. Pointer-to-Array: A single pointer pointing to an entire 5-int array
    int (*ptr_to_arr)[10] = &arr; // pointer to an array of 10 ints
    printf("address of arr = %p | address of ptr_to_arr = %p\n", (void *)arr, (void *)ptr_to_arr);
    // Adding 1 jumps over the ENTIRE 5-element array (5 * sizeof(int) bytes)
    printf("ptr_to_arr = %p , ptr_to_arr + 1 = %p | jumped bytes = %zu\n",
            (void *)(ptr_to_arr) , (void *)(ptr_to_arr + 1),sizeof(*ptr_to_arr));// 5 * sizeof(int) bytes ahead
    
    /*accessing 3rd element*/
    printf("3rd element = %d\n",*(*ptr_to_arr + 2));


    // B. Array-of-Pointers: An array holding 3 independent int pointers
    int x = 100 , y = 200, z = 300;
    int *arr_of_ptr[3] = {&x, &y, &z}; // array of 3 int pointers

    printf("address of arr_of_ptr = %p\n", (void *)arr_of_ptr);
    printf("three values of array via array-of-pointers: {%d} {%d} {%d} \n",**(arr_of_ptr + 0),**(arr_of_ptr + 1),**(arr_of_ptr + 2));
    
    /* =====================================================================
     * 5. THE ONE-PAST-END RULE
     * ===================================================================== */
    printf("--- 5. The One-Past-End Rule ---\n");
    // C11 (6.5.6p8) allows forming a pointer one element past the end of an array.
    // Valid for comparison and subtraction, NEVER valid to dereference!
    int *ptr_end = arr +10; // points to one-past-the-end of arr

    for(int *cur = arr; cur < ptr_end ; cur++){
        printf("cur = %p | value = %d\n", (void *)cur,*cur);
    }
    printf("\nElements counted via (p_end - arr): %td\n\n", ptr_end - arr);

    /* =====================================================================
     * 6. FULL 2D ARRAY TRAVERSAL USING POINTER ARITHMETIC ONLY (NO [])
     * ===================================================================== */
    printf("--- 6. 2D Array Traversal (Pure Pointer Arithmetic) ---\n");
    int matrix[3][4] = {
        { 1,  2,  3,  4},
        { 5,  6,  7,  8},
        { 9, 10, 11, 12}
    };

    // 'matrix' decays to a pointer to its first row: int (*)[4]
    int (*row_ptr)[4] = matrix;
    int (*row_end)[4] = matrix + 3; // One-past-end row pointer

    while (row_ptr < row_end) {
        // Dereferencing row_ptr yields the row array (int[4]), 
        // which decays to a pointer to its first int: int *
        int *col_ptr = *row_ptr;
        int *col_end = *row_ptr + 4; // One-past-end element pointer in this row

        while (col_ptr < col_end) {
            printf("%2d ", *col_ptr);
            ++col_ptr;
        }
        printf("\n");
        ++row_ptr;
    }
    return 0;
}