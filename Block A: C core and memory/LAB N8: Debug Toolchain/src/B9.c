#include <stdio.h>
#include <stddef.h>

int main(void) {
    int weights[5] = {10, 20, 30, 40, 50};
    int total = 0;
    size_t i = 4; // Start at the last valid index of the 5-element array

    printf("Starting countdown loop...\n");

    // BUG: size_t is unsigned, so (i >= 0) is ALWAYS true.
    // When i == 0 and decrements (i--), it wraps around to SIZE_MAX (e.g., 18446744073709551615).
    while (i >= 0) {
        total += weights[i]; // Will read out-of-bounds once i wraps around!
        i--;
    }

    // Unreachable code
    printf("Final total: %d\n", total);
    return 0;
}
