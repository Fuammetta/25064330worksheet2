#ifndef FRAMEBUFFER_H // Check whether this header was already included
#define FRAMEBUFFER_H // Define FRAMEBUFFER_H to prevent duplicate inclusion

void fb_move(unsigned short x, unsigned short y); // Move the cursor to column x and row y

void fb_set_color(unsigned char foreground, unsigned char background); // Set text and background colours

void fb_clear(void); // Clear the entire screen

void fb_putc(char character); // Display one character

void fb_write(const char *text); // Display a complete string of text

void fb_write_number(unsigned int number); // Display an unsigned integer

#endif // End the header protection