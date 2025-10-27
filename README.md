# MicroKernel-Support-bc-Calculator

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

