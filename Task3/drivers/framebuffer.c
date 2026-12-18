#include "framebuffer.h" // Include our framebuffer function declarations

#define FB_WIDTH 80  // Define the screen width as 80 columns
#define FB_HEIGHT 25 // Define the screen height as 25 rows

#define FB_MEMORY 0xB8000 // Define the VGA framebuffer memory address

static volatile unsigned short *const framebuffer = (volatile unsigned short *)FB_MEMORY; // Access VGA screen memory

static unsigned short cursor_x = 0; // Store the current horizontal cursor position
static unsigned short cursor_y = 0; // Store the current vertical cursor position

static unsigned char text_color = 0x0F; // Set the default colour to white text on black

// Send one byte of data to a hardware I/O port
static inline void outb(unsigned short port, unsigned char value)
{
    // Use the x86 OUT instruction to send the value to the port
    __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

// Update the cursor position shown by the VGA hardware
static void fb_update_cursor(void)
{
    // Store the cursor's position as one number
    unsigned short position;

    // Convert the (x, y) coordinates into a screen position
    position = cursor_y * FB_WIDTH + cursor_x;

    // Select VGA cursor register 14 (the high byte)
    outb(0x3D4, 14);

    // Send the high byte of the cursor position
    outb(0x3D5, (position >> 8) & 0xFF);

    // Select VGA cursor register 15 (the low byte)
    outb(0x3D4, 15);

    // Send the low byte of the cursor position
    outb(0x3D5, position & 0xFF);
}

// Move the cursor to a specific screen coordinate
void fb_move(unsigned short x, unsigned short y)
{
    // Check whether the requested X coordinate is outside the screen
    if (x >= FB_WIDTH)
        x = FB_WIDTH - 1;

    // Check whether the requested Y coordinate is outside the screen
    if (y >= FB_HEIGHT)
        y = FB_HEIGHT - 1;

    // Save the new horizontal cursor position
    cursor_x = x;

    // Save the new vertical cursor position
    cursor_y = y;

    // Update the actual VGA hardware cursor
    fb_update_cursor();
}

// Set the foreground (text) and background colours
void fb_set_color(unsigned char foreground, unsigned char background)
{
    // Put the background colour in the upper 4 bits
    // and the foreground colour in the lower 4 bits
    text_color = ((background & 0x0F) << 4) | (foreground & 0x0F);
}

// Display one character on the screen
void fb_putc(char character)
{
    // If the character is a newline
    if (character == '\n')
    {
        // Move the cursor to the beginning of the next row
        cursor_x = 0;
        cursor_y++;
    }
    // If the character is a carriage return
    else if (character == '\r')
    {
        // Move the cursor to the beginning of the current row
        cursor_x = 0;
    }
    else
    {
        // Calculate the position in framebuffer memory
        unsigned short position = cursor_y * FB_WIDTH + cursor_x;

        // Combine the text colour and character into one value
        framebuffer[position] = ((unsigned short)text_color << 8) | (unsigned char)character;

        // Move the cursor one column to the right
        cursor_x++;

        // Check whether the cursor has reached the end of the row
        if (cursor_x >= FB_WIDTH)
        {
            // Move to the beginning of the next row
            cursor_x = 0;
            cursor_y++;
        }
    }

    // Check whether the cursor has moved beyond the bottom of the screen
    if (cursor_y >= FB_HEIGHT)
    {
        // Move the remaining rows up by one row
        for (unsigned int i = 0; i < FB_WIDTH * (FB_HEIGHT - 1); i++)
        {
            framebuffer[i] = framebuffer[i + FB_WIDTH];
        }

        // Clear the last row
        for (unsigned int i = FB_WIDTH * (FB_HEIGHT - 1); i < FB_WIDTH * FB_HEIGHT; i++)
        {
            framebuffer[i] = ((unsigned short)text_color << 8) | ' ';
        }

        // Keep the cursor on the last row
        cursor_y = FB_HEIGHT - 1;
    }

    // Update the visible VGA cursor
    fb_update_cursor();
}

// Display a complete string of text on the screen
void fb_write(const char *text)
{
    // Continue until we reach the end of the string
    while (*text != '\0')
    {
        // Display the current character
        fb_putc(*text);

        // Move to the next character in the string
        text++;
    }
}

// Display an unsigned integer on the screen
void fb_write_number(unsigned int number)
{
    // Create a temporary array to store the digits
    char buffer[10];

    // Keep track of how many digits we have stored
    int index = 0;

    // Extract the digits from the number
    do
    {
        // Convert the last digit into its character form
        buffer[index] = '0' + (number % 10);

        // Remove the last digit from the number
        number = number / 10;

        // Move to the next position in the buffer
        index++;
    } while (number > 0);

    // Print the digits in the correct order
    while (index > 0)
    {
        // Move backwards through the buffer
        index--;

        // Display the digit
        fb_putc(buffer[index]);
    }
}

// Clear the entire screen
void fb_clear(void)
{
    // Go through every position in the framebuffer
    for (unsigned int i = 0; i < FB_WIDTH * FB_HEIGHT; i++)
    {
        // Replace the character at this position with a blank space
        // Keep the currently selected text and background colours
        framebuffer[i] = ((unsigned short)text_color << 8) | ' ';
    }

    // Reset the horizontal cursor position to column 0
    cursor_x = 0;

    // Reset the vertical cursor position to row 0
    cursor_y = 0;

    // Update the visible VGA cursor
    fb_update_cursor();
}
