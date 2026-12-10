CC = i686-linux-gnu-gcc
NASM = nasm

CFLAGS = -m32 -std=gnu11 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector
LDFLAGS = -m32 -nostdlib -no-pie -Ttext 0x100000

all: myos.iso

boot.o: src/boot.asm
    $(NASM) -f elf32 src/boot.asm -o boot.o

kernel.o: src/kernel.c
    $(CC) $(CFLAGS) -c src/kernel.c -o kernel.o

kernel.elf: boot.o kernel.o
    $(CC) $(LDFLAGS) boot.o kernel.o -o kernel.elf
    grub-file --is-x86-multiboot kernel.elf

myos.iso: kernel.elf boot/grub.cfg
    mkdir -p iso/boot/grub
    cp kernel.elf iso/boot/kernel.elf
    cp boot/grub.cfg iso/boot/grub/grub.cfg
    grub-mkrescue -o myos.iso iso

run: myos.iso
    qemu-system-i386 -cdrom myos.iso

clean:
    rm -rf boot.o kernel.o kernel.elf myos.iso iso