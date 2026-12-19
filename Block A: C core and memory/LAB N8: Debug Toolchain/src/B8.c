#include <stdio.h>

void level3(int *ptr, int *arr, int count) {
    int local_l3 = count * 100;
    printf("[level3] Entering with count=%d, local_l3=%d, arr[0]=%d\n", 
           count, local_l3, arr[0]);

    // BUG: Dereferencing ptr which was set to NULL in level2
    printf("[level3] Dereferencing ptr: %d\n", *ptr); 
}

void level2(int *ptr, int *arr, int count) {
    int local_l2 = arr[count - 1];
    count++;
    
    // BUG: Overwriting the pointer with NULL before passing it down
    ptr = NULL; 

    printf("[level2] Calling level3 with count=%d, local_l2=%d\n", count, local_l2);
    level3(ptr, arr, count);
}

void level1(int *ptr, int *arr, int count) {
    int local_l1 = *ptr + arr[0];
    count++;

    printf("[level1] Calling level2 with count=%d, local_l1=%d\n", count, local_l1);
    level2(ptr, arr, count);
}

int main(void) {
    int target_val = 42;
    int *ptr = &target_val;
    int data_array[4] = {10, 20, 30, 40};
    int counter = 1;

    printf("[main] Starting with target_val=%d, counter=%d\n", *ptr, counter);
    level1(ptr, data_array, counter);

    return 0;
}
