
# Tiny Operating System

## 1. Introduction

This project is a basic Tiny Operating System developed as part of the Operating Systems coursework.

The purpose of this project is to understand how an operating system works, how a kernel is developed, and how hardware can be controlled using Assembly and C programming.

The project includes:

- A basic kernel written in C.
- Arithmetic functions written in C.
- A VGA framebuffer driver.
- A Makefile to compile and build the operating system.
- QEMU to run and test the operating system in a virtual machine.

## 2. Project Objectives

The main objectives of this project are:

1. Understand the basic structure of an operating system.
2. Develop a basic kernel using C and Assembly.
3. Implement and test arithmetic functions.
4. Create a framebuffer driver to display text on the screen.
5. Build and run the operating system using QEMU.

## 3. Project Structure

The project is organised into different files and folders. Each file has a specific responsibility in developing and running the operating system.

### Directory Structure

```text
25064330worksheet2-main/
│
├── drivers/
│   ├── framebuffer.c
│   └── framebuffer.h
│
├── iso/
│   └── boot/
│       └── grub/
│
├── functions.c
├── functions.h
├── kernel.c
├── loader.asm
├── link.ld
├── Makefile
├── README.md
├── kernel.elf
└── os.iso
```

### File Descriptions

| File or Folder | Description |
|---|---|
| `drivers/` | Contains hardware driver source files |
| `framebuffer.c` | Implements framebuffer functions |
| `framebuffer.h` | Declares framebuffer functions |
| `iso/` | Contains files used to create the bootable ISO |
| `functions.c` | Implements arithmetic functions |
| `functions.h` | Declares arithmetic functions |
| `kernel.c` | Contains the main kernel code |
| `loader.asm` | Contains the Assembly bootloader |
| `link.ld` | Defines how the kernel is arranged in memory |
| `Makefile` | Automates compilation and building |
| `kernel.elf` | Compiled kernel executable |
| `os.iso` | Bootable operating system image |


## 4. Kernel Implementation (kernel.c)

The kernel is the core component of the operating system. It controls the main operations and connects different parts of the system.

In this project, the main kernel function is called `kernel_main()`. It is responsible for running the arithmetic tests and displaying information on the screen using the framebuffer driver.

### Main Responsibilities

The kernel performs the following tasks:

1. Clears the screen using `fb_clear()`.
2. Sets text colours using `fb_set_color()`.
3. Moves the cursor using `fb_move()`.
4. Displays text using `fb_write()`.
5. Calls arithmetic functions to test addition, multiplication and squaring.
6. Displays calculation results using `fb_write_number()`.
7. Checks whether the calculation results are correct.
8. Displays a success or failure message.


### Arithmetic Tests

The kernel tests three arithmetic functions:

| Function | Input | Expected Result |
|---|---|---|
| `sum_of_three()` | 1, 2, 3 | 6 |
| `multiply()` | 4, 5 | 20 |
| `square()` | 6 | 36 |

If all three tests return the expected results, the kernel returns `0xC0DEF00D`.

If any test fails, the kernel returns `0xBAD00001`.

### Purpose

The kernel brings together the arithmetic functions and framebuffer driver to demonstrate that the operating system can execute calculations and display their results.
### Arithmetic Test Results

The arithmetic functions were tested by running the operating system in QEMU.

The expected results were:

- Addition: 1 + 2 + 3 = 6
- Multiplication: 4 * 5 = 20
- Square: 6 * 6 = 36

All three tests passed successfully.

## 4. Kernel Implementation (kernel.c)

The kernel is the core component of the operating system. It controls the main operations and connects different parts of the system.

In this project, the main kernel function is called `kernel_main()`. It is responsible for running the arithmetic tests and displaying information on the screen using the framebuffer driver.

### Main Responsibilities

[Keep your existing list here.]

### Arithmetic Tests

[Keep your existing table and return-code explanation here.]

### Arithmetic Test Results

The arithmetic functions were tested by running the operating system in QEMU.

The expected results were:

- Addition: 1 + 2 + 3 = 6
- Multiplication: 4 * 5 = 20
- Square: 6 * 6 = 36

All three tests passed successfully.

### Purpose

The kernel brings together the arithmetic functions and framebuffer driver to demonstrate that the operating system can execute calculations and display their results.

## 6. Framebuffer Driver (framebuffer.c)

The framebuffer driver is responsible for displaying text on the screen. It allows the kernel to show messages and information to the user.

In this project, the framebuffer driver is implemented in `drivers/framebuffer.c`, while its function declarations are stored in `drivers/framebuffer.h`.

### Main Responsibilities

The framebuffer driver performs the following tasks:

1. Clears the screen using `fb_clear()`.
2. Changes the cursor position using `fb_move()`.
3. Sets text colours using `fb_set_color()`.
4. Displays individual characters using `fb_putc()`.
5. Displays text using `fb_write()`.
6. Displays numbers using `fb_write_number()`.

### How It Works

The driver uses VGA text mode memory to display characters on the screen. It also updates the cursor position and controls the text colours.

The `fb_write()` function displays text by repeatedly calling `fb_putc()`. This allows the kernel to display messages and calculation results.

### Purpose

The framebuffer driver allows the kernel to display information on the screen, making it easier for users to see the operating system's output.

## 7. Build System (Makefile)

The Makefile is used to automate the process of compiling and building the operating system. It contains commands that compile the C and Assembly source files and combine them to create the operating system.

### Main Responsibilities

The Makefile performs the following tasks:

1. Compiles the C source files.
2. Compiles the Assembly bootloader.
3. Links the compiled files to create the kernel.
4. Creates the bootable ISO image.
5. Provides commands to clean previous build files.

### Build Commands

The following commands are used to build and run the operating system:

| Command | Description |
|---|---|
| `make clean` | Removes previous build files |
| `make` | Compiles and builds the operating system |
| `make run` | Runs the operating system using QEMU |

### Purpose

The Makefile simplifies the development process by allowing the operating system to be built and tested using a few terminal commands.

## 7. Build System (Makefile)

The Makefile is used to automate the process of compiling and building the operating system. It contains instructions for compiling the C and Assembly source files and combining them to create the kernel.

### Main Responsibilities

The Makefile performs the following tasks:

1. Compiles the C source files.
2. Compiles the Assembly bootloader.
3. Links the compiled files to create the kernel.
4. Creates the bootable ISO image.
5. Provides commands to clean previous build files.

### Build Commands

The following commands are used to build and run the operating system:

| Command | Description |
|---|---|
| `make clean` | Removes previous build files |
| `make` | Compiles and builds the operating system |
| `make run` | Runs the operating system using QEMU |

### Purpose

The Makefile simplifies the development process by automating build tasks. This allows the operating system to be compiled and tested using a few terminal commands.

## 8. Running the Operating System using QEMU

QEMU is used to run and test the Tiny Operating System in a virtual machine. It allows the operating system to be tested without installing it directly onto a physical computer.

### Running the Operating System

The operating system can be started using the following command:

```bash
make run
```

This command launches QEMU and loads the bootable ISO image created during the build process.

### Test Results

When the operating system runs successfully, it displays the following information:

- The Tiny Operating System title.
- The results of the arithmetic calculations.
- A message confirming that the framebuffer is working.
- A message confirming that all tests have passed.

### Purpose

Using QEMU makes it possible to test the operating system in a virtual environment and check whether the kernel and framebuffer driver work correctly.

## 9. Conclusion

This project provided practical experience in developing a basic Tiny Operating System using C and Assembly.

During the development process, arithmetic functions were implemented and tested, a VGA framebuffer driver was created, and a basic kernel was developed to connect these components.

The operating system was successfully compiled and tested using QEMU. The tests confirmed that the arithmetic functions produced the expected results and that the framebuffer could display text on the screen.

Overall, this project helped demonstrate the basic concepts of operating system development, including kernel programming, hardware interaction and system testing.