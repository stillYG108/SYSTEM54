#include <stdio.h>
#include <limits.h>

int main(void) {
    // 1. Signed integer overflow (Undefined Behavior)
    volatile int a = INT_MAX;
    int overflow_result = a + 1;

    // 2. Bad bit-shift: shifting a 32-bit int by >= 32 or < 0 (Undefined Behavior)
    volatile int shift_amt = 32;
    int bad_shift_1 = 1 << shift_amt;

    int neg_shift = -1;
    int bad_shift_2 = 1 << neg_shift;

    printf("Overflow result: %d\n", overflow_result);
    printf("Shift by 32: %d\n", bad_shift_1);
    printf("Shift by -1: %d\n", bad_shift_2);

    return 0;
}
