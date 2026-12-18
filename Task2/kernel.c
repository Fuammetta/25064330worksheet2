#include "functions.h"

// Store the results of the arithmetic tests
volatile int test_sum;
volatile int test_multiply;
volatile int test_square;

// Main function called by the Assembly bootloader
int kernel_main(void)
{
    // Test addition: 1 + 2 + 3 = 6
    test_sum = sum_of_three(1, 2, 3);

    // Test multiplication: 4 * 5 = 20
    test_multiply = multiply(4, 5);

    // Test square: 6 * 6 = 36
    test_square = square(6);

    // Check whether all calculations are correct
    if (test_sum == 6 &&
        test_multiply == 20 &&
        test_square == 36)
    {
        return 0xC0DEF00D;
    }

    // Return an error code if a test fails
    return 0xBAD00001;
}
