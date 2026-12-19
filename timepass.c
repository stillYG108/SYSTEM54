#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

// Helper to print an 8-bit binary representation
void print_bin8(const char *label, uint8_t val) {
    printf("%-24s: 0b", label);
    for (int i = 7; i >= 0; i--) {
        printf("%u", (val >> i) & 1U);
    }
    printf(" (0x%02X / %u)\n", val, val);
}

// 1-4: Core Single-Bit Operations
uint8_t bit_set(uint8_t val, uint8_t pos)    { return val | (1U << pos); }
uint8_t bit_clear(uint8_t val, uint8_t pos)  { return val & ~(1U << pos); }
uint8_t bit_toggle(uint8_t val, uint8_t pos) { return val ^ (1U << pos); }
bool    bit_test(uint8_t val, uint8_t pos)   { return (val & (1U << pos)) != 0; }

// 5-6: Multi-Bit Field Operations
uint8_t field_extract(uint8_t val, uint8_t pos, uint8_t width) {
    uint8_t mask = (uint8_t)((1U << width) - 1U);
    return (val >> pos) & mask;
}

uint8_t field_insert(uint8_t dest, uint8_t pos, uint8_t width, uint8_t new_val) {
    uint8_t mask = (uint8_t)((1U << width) - 1U);
    dest &= ~(mask << pos);               // Clear target field
    return dest | ((new_val & mask) << pos); // Insert masked new value
}

// Popcount Method 1: Brian Kernighan's Algorithm (loops only once per '1' bit)
uint32_t popcount_kernighan(uint32_t x) {
    uint32_t count = 0;
    while (x != 0) {
        x &= (x - 1U); // Clears the lowest set bit
        count++;
    }
    return count;
}

// Popcount Method 2: SWAR (SIMD Within A Register) parallel bit-sum
uint32_t popcount_swar(uint32_t x) {
    x = x - ((x >> 1) & 0x55555555U);
    x = (x & 0x33333333U) + ((x >> 2) & 0x33333333U);
    x = (x + (x >> 4)) & 0x0F0F0F0FU;
    return (x * 0x01010101U) >> 24;
}

// Power-of-two check (0 is not a power of two)
bool is_power_of_two(uint32_t x) {
    return (x != 0) && ((x & (x - 1U)) == 0);
}

// Round value up to the next multiple of a power-of-two alignment
size_t align_up(size_t val, size_t alignment) {
    // Example: val=13, alignment=8 -> (13 + 7) & ~7 = 20 & ~7 = 16
    return (val + (alignment - 1U)) & ~(alignment - 1U);
}

// Extra Task 1: Isolate the lowest set bit (two's complement negation trick)
uint8_t isolate_lowest_set_bit(uint8_t x) {
    return x & (uint8_t)(-(int8_t)x);
}

// Extra Task 2: In-place XOR swap without temporary storage
void xor_swap(uint32_t *a, uint32_t *b) {
    if (a != b) { // Guard against self-aliasing, which would zero the value
        *a ^= *b;
        *b ^= *a;
        *a ^= *b;
    }
}

int main(void) {
    printf("=== 1. CORE BIT OPERATIONS ===\n");
    uint8_t reg = 0b01010010;
    print_bin8("Initial value", reg);

    reg = bit_set(reg, 3);
    print_bin8("After set bit 3", reg);

    reg = bit_clear(reg, 4);
    print_bin8("After clear bit 4", reg);

    reg = bit_toggle(reg, 1);
    print_bin8("After toggle bit 1", reg);

    printf("Is bit 6 set?           : %s\n\n", bit_test(reg, 6) ? "Yes" : "No");

    printf("=== 2. FIELD OPERATIONS ===\n");
    uint8_t packet = 0b10110100; // Bits [5:3] = 0b110 (6)
    print_bin8("Packet", packet);
    uint8_t extracted = field_extract(packet, 3, 3);
    printf("Extracted bits [5:3]    : %u\n", extracted);

    packet = field_insert(packet, 3, 3, 2); // Insert 0b010 (2) into bits [5:3]
    print_bin8("Inserted 2 at [5:3]", packet);
    printf("\n");

    printf("=== 3. POPCOUNT, POWER-OF-2 & ALIGNMENT ===\n");
    uint32_t num = 0xB5; // 0b10110101 -> five 1-bits
    printf("Popcount (Kernighan)    : %u\n", popcount_kernighan(num));
    printf("Popcount (SWAR)         : %u\n", popcount_swar(num));
    printf("Is 64 power of 2?       : %s\n", is_power_of_two(64) ? "Yes" : "No");
    printf("Is 60 power of 2?       : %s\n", is_power_of_two(60) ? "Yes" : "No");
    printf("Align 19 to 8-byte bound: %zu\n\n", align_up(19, 8));

    printf("=== 4. EXTRA SYSTEMS BIT TASKS ===\n");
    uint8_t irq_flags = 0b01101000; // Lowest active IRQ is bit 3 (0b00001000 = 8)
    print_bin8("Pending IRQs", irq_flags);
    print_bin8("Lowest active IRQ", isolate_lowest_set_bit(irq_flags));

    uint32_t x = 42, y = 99;
    xor_swap(&x, &y);
    printf("After XOR swap (42, 99) : x=%u, y=%u\n", x, y);

    return 0;
}