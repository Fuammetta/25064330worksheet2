
# Select NASM as the Assembly compiler
AS = nasm
ASFLAGS = -f elf32

# Select GCC as the C compiler
CC = gcc

# Configure GCC for a 32-bit freestanding kernel
CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector \
         -fno-builtin -fno-asynchronous-unwind-tables -O0

# Configure the linker
LDFLAGS = -T link.ld -melf_i386 -z noexecstack

# Default target: build the operating system ISO
all: os.iso

# Compile the Assembly bootloader
loader.o: loader.asm
	$(AS) $(ASFLAGS) loader.asm -o loader.o

# Compile the main kernel
kernel.o: kernel.c functions.h drivers/framebuffer.h
	$(CC) $(CFLAGS) -c kernel.c -o kernel.o

# Compile the arithmetic functions
functions.o: functions.c functions.h
	$(CC) $(CFLAGS) -c functions.c -o functions.o

# Compile the framebuffer driver0ul
drivers/framebuffer.o: drivers/framebuffer.c drivers/framebuffer.h
	$(CC) $(CFLAGS) -c drivers/framebuffer.c -o drivers/framebuffer.o

# Link all compiled files into one kernel
kernel.elf: loader.o kernel.o functions.o drivers/framebuffer.o link.ld
	ld $(LDFLAGS) loader.o kernel.o functions.o drivers/framebuffer.o -o kernel.elf

# Create a bootable ISO image
os.iso: kernel.elf iso/boot/grub/menu.lst
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito \
	    -no-emul-boot -boot-load-size 4 -A os \
	    -input-charset utf8 -quiet -boot-info-table \
	    -o os.iso iso

# Run the OS in QEMU
run: os.iso
	qemu-system-i386 -display curses \
	    -monitor telnet::49152,server,nowait \
	    -serial mon:stdio -boot d -cdrom os.iso \
	    -m 32 -d cpu -D logQ.txt

# Remove generated files
clean:
	rm -f *.o drivers/*.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run clean
