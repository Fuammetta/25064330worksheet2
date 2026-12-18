# Tiny Operating System

## 1. Introduction

This project is a basic Tiny Operating System developed as part of the Operating Systems coursework.

The purpose of this project is to understand how an operating system works, how a kernel is developed, and how hardware can be controlled using Assembly and C programming.

The project is divided into three tasks, with each task demonstrating a different stage of operating system development.

## 2. Project Objectives

The main objectives of this project are:

1. Understand the basic structure of an operating system.
2. Develop a basic bootloader using Assembly.
3. Implement and test arithmetic functions using C.
4. Develop a basic kernel.
5. Create a VGA framebuffer driver to display text.
6. Build and run the operating system using QEMU.

## 3. Project Structure

The project is organised into three separate folders. Each folder contains the files required to build and run its corresponding task independently.

### Directory Structure

```text
25064330worksheet2-main/
│
├── Task1/
│   ├── iso/
│   │   └── boot/grub/
│   ├── Makefile
│   ├── loader.asm
│   └── link.ld
│
├── Task2/
│   ├── iso/
│   │   └── boot/grub/
│   ├── Makefile
│   ├── loader.asm
│   ├── kernel.c
│   ├── functions.c
│   ├── functions.h
│   └── link.ld
│
├── Task3/
│   ├── drivers/
│   │   ├── framebuffer.c
│   │   └── framebuffer.h
│   ├── iso/
│   │   └── boot/grub/
│   ├── screenshot/
│   ├── Makefile
│   ├── loader.asm
│   ├── kernel.c
│   ├── functions.c
│   ├── functions.h
│   └── link.ld
│
├── screenshot/
├── .gitignore
└── README.md
```

### Main File Descriptions

| File | Description |
|---|---|
| `loader.asm` | Contains the Assembly bootloader. |
| `kernel.c` | Contains the main kernel code. |
| `functions.c` | Implements arithmetic functions. |
| `functions.h` | Declares arithmetic functions. |
| `framebuffer.c` | Implements framebuffer functions. |
| `framebuffer.h` | Declares framebuffer functions. |
| `link.ld` | Defines how the kernel is arranged in memory. |
| `Makefile` | Automates compilation and building. |
| `iso/` | Contains files used to create the bootable ISO. |

## 4. Task 1 – Basic Bootloader

Task 1 introduces the basic bootloader using Assembly language.

The bootloader contains the Multiboot header required by GRUB. It also defines a loader entry point and places a test value into the EAX register.

### Main Responsibilities

1. Defines the Multiboot magic number.
2. Defines the bootloader flags and checksum.
3. Provides the loader entry point.
4. Loads the test value `0xCAFEBABE` into the EAX register.
5. Uses an infinite loop to keep the processor running.

### Test Result

The bootloader was built and executed using QEMU.

The CPU log was checked to confirm that the EAX register contained:

`EAX=cafebabe`

This confirms that the bootloader reached the expected test instruction.

## 5. Task 2 – Kernel and Arithmetic Functions

Task 2 extends the basic operating system by introducing a C kernel and arithmetic functions.

The Assembly bootloader transfers control to the `kernel_main()` function written in C.

### Arithmetic Functions

Three arithmetic functions were implemented:

| Function | Input | Expected Result |
|---|---|---|
| `sum_of_three()` | 1, 2, 3 | 6 |
| `multiply()` | 4, 5 | 20 |
| `square()` | 6 | 36 |

### Main Responsibilities

1. Implements arithmetic functions in `functions.c`.
2. Declares function prototypes in `functions.h`.
3. Calls the arithmetic functions from `kernel_main()`.
4. Stores the calculation results.
5. Checks whether all results match the expected values.

If all tests pass, the kernel returns `0xC0DEF00D`.

If a test fails, the kernel returns `0xBAD00001`.

### Test Result

The operating system was executed using QEMU, and the CPU log was checked.

The EAX register showed:

`EAX=c0def00d`

This confirms that all three arithmetic tests passed.

## 6. Task 3 – Framebuffer Driver

Task 3 extends the kernel by introducing a VGA framebuffer driver to display text on the screen.

The framebuffer driver is implemented in `drivers/framebuffer.c`, while its function declarations are stored in `drivers/framebuffer.h`.

### Main Responsibilities

The framebuffer driver provides functions to:

1. Clear the screen using `fb_clear()`.
2. Change the cursor position using `fb_move()`.
3. Set text colours using `fb_set_color()`.
4. Display individual characters using `fb_putc()`.
5. Display text using `fb_write()`.
6. Display numbers using `fb_write_number()`.

### How It Works

The driver uses VGA text mode memory to display characters on the screen. It also updates the cursor position and controls text colours.

The `fb_write()` function displays text by repeatedly calling `fb_putc()`.

### Kernel Implementation

The kernel uses the framebuffer functions to display:

- The Tiny Operating System title.
- Task information.
- Arithmetic calculation results.
- A framebuffer success message.
- A message confirming that all tests have passed.

The arithmetic functions are also tested again to ensure that they work correctly with the framebuffer implementation.

### Test Result

The operating system was built and executed using QEMU.

The CPU log showed the success return value:

`EAX=c0def00d`

This confirms that the arithmetic tests passed in Task 3.

## 7. Build System

Each task has its own Makefile. This allows each task to be compiled and tested independently.

### Build Commands

Before building a task, enter its folder.

For example, to build Task 1:

```bash
cd Task1
make clean
make
make run
```

For Task 2:

```bash
cd Task2
make clean
make
make run
```

For Task 3:

```bash
cd Task3
make clean
make
make run
```

### Makefile Commands

| Command | Description |
|---|---|
| `make clean` | Removes previous generated build files. |
| `make` | Compiles and builds the operating system. |
| `make run` | Runs the operating system using QEMU. |

## 8. Testing Using QEMU

QEMU is used to run and test the operating system in a virtual machine.

It allows the operating system to be tested without installing it directly onto a physical computer.

Each task was built and tested independently.

The CPU logs were used to check the expected register values and confirm that the relevant test code executed successfully.

## 9. Conclusion

This project provided practical experience in developing a basic Tiny Operating System using Assembly and C.

The three tasks demonstrate the development process step by step, starting with a basic bootloader, followed by a C kernel with arithmetic functions, and finally a framebuffer driver for displaying text.

The tasks were successfully compiled and tested using QEMU.

Overall, this project helped demonstrate fundamental operating system concepts, including bootloading, kernel programming, arithmetic operations, hardware interaction and system testing.