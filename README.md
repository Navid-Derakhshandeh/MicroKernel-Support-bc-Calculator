# MicroKernel-Support-bc-Calculator

I have developed a microkernel that supports the bc calculator. I used GNU GRUB as the bootloader to initialize the microkernel. Additionally, I created a custom linker that compiles C code into assembly. GRUB has been configured to boot the microkernel correctly.

This microkernel also includes a simple command prompt with built-in commands such as help, clear, and reboot. It supports keyboard input in two modes: shift map and character map, allowing for flexible input handling.

The linker.ld file is a custom linker script used during the build process. It plays a critical role in transforming source code into a bootable kernel image.

•It defines how the compiled C code (kernel.c) and assembly (boot.asm) are linked together into a final binary (os-image.bin or kernel.iso) that can be booted by GRUB.

This linker script ensures that:

•The entry point is correctly set (usually to the bootloader or kernel start function).

•The memory layout is properly defined for the microkernel, including sections like .text, .data, and .bss.

•The output is in ELF format or raw binary suitable for booting.

kernel.c: Contains the core logic of the microkernel, including prompt commands and input handling.

boot.asm: Assembly code for low-level bootstrapping and initial setup.

grub.cfg: GRUB configuration file that defines how the kernel is loaded.

kernel.elf, kernel.o, os-image.bin: Output files generated during compilation and linking, used for booting and debugging.

sudo apt update

sudo apt install gcc-multilib g++-multilib binutils grub-pc-bin xorriso qemu-system-x86 grub-common mtools kpartx nasm gdb

gcc -m32 -ffreestanding -fno-pie -fno-pic -c kernel.c -o kernel.o

ld -m elf_i386 -T linker.ld -o kernel.elf kernel.o

mkdir -p iso/boot/grub

cp kernel.elf iso/boot/

cp grub.cfg iso/boot/grub/

grub-mkrescue -o kernel.iso iso

qemu-system-x86_64 -cdrom kernel.iso

<img width="810" height="580" alt="Screenshot From 2025-10-28 00-44-15" src="https://github.com/user-attachments/assets/3b8dd81a-967d-4da3-8c8f-ea87028e6a1c" />

<img width="810" height="580" alt="Screenshot From 2025-10-28 00-44-32" src="https://github.com/user-attachments/assets/02b62bee-491e-46ad-bf8a-f7e7912ecb07" />

<img width="810" height="580" alt="Screenshot From 2025-10-28 00-44-51" src="https://github.com/user-attachments/assets/2a91e898-1c21-437d-93b8-164c5c6c7dac" />

