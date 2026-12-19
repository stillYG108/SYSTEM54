#include <stdio.h>
#include <stddef.h>

int main(void) {
    volatile int counter = 0;
    size_t i = 4;

    printf("Starting countdown loop...\n");

    // BUG: size_t is unsigned, so (i >= 0) is ALWAYS true.
    // When i == 0 and decrements (i--), it wraps around to SIZE_MAX.
    while (i >= 0) {
        counter++; // Safely spins indefinitely without out-of-bounds access
        i--;
    }

    // Unreachable code
    printf("Final counter: %d\n", counter);
    return 0;
}
