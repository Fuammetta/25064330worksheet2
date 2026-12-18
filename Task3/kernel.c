// Include the header for the arithmetic functions
#include "functions.h"

// Include the header for our framebuffer driver
#include "drivers/framebuffer.h"

// Store the result of addition
volatile int test_sum;

// Store the result of multiplication
volatile int test_multiply;

// Store the result of squaring a number
volatile int test_square;

// Main function called when the operating system starts
int kernel_main(void)
{
    // Clear the screen before displaying anything
    fb_clear();

    // Set the text colour to white and background to black
    fb_set_color(15, 0);

    // Move the cursor to the top-left corner
    fb_move(0, 0);

    // Display the operating system title
    fb_write("TINY OPERATING SYSTEM");

    // Change the text colour to yellow
    fb_set_color(14, 0);

    // Move to column 0, row 2
    fb_move(0, 2);

    // Display the Task 3 heading
    fb_write("Task 3: Framebuffer Test");

    // Test addition: 1 + 2 + 3 = 6
    test_sum = sum_of_three(1, 2, 3);

    // Test multiplication: 4 * 5 = 20
    test_multiply = multiply(4, 5);

    // Test square: 6 * 6 = 36
    test_square = square(6);

    // Change the text colour back to white
    fb_set_color(15, 0);

    // Move to row 4
    fb_move(0, 4);

    // Display the addition result label
    fb_write("Addition result: ");

    // Display the actual addition result
    fb_write_number(test_sum);

    // Move to row 5
    fb_move(0, 5);

    // Display the multiplication result label
    fb_write("Multiplication result: ");

    // Display the multiplication result
    fb_write_number(test_multiply);

    // Move to row 6
    fb_move(0, 6);

    // Display the square result label
    fb_write("Square result: ");

    // Display the square result
    fb_write_number(test_square);

    // Change the text colour to green
    fb_set_color(2, 0);

    // Move to row 8
    fb_move(0, 8);

    // Display a success message
    fb_write("Framebuffer is working!");

    fb_move(0,10);

    fb_write("Hoang Minh");

    fb_set_color(3,0);

    // Check whether all three calculations are correct
    if (test_sum == 6 &&
        test_multiply == 20 &&
        test_square == 36)
    {
        // Move to row 10
        fb_move(0, 10);

        // Display the successful test message
        fb_write("All tests passed!");

        // Return the success code
        return 0xC0DEF00D;
    }

    // Change the text colour to red if a test fails
    fb_set_color(4, 0);

    // Move to row 10
    fb_move(0, 10);

    // Display the failure message
    fb_write("A test failed!");

    // Return the failure code
    return 0xBAD00001;
}