void kernel_main(void) {
    volatile unsigned short *vga = (volatile unsigned short *)0xB8000;
    const char text[] = "Hello from my kernel!";

    for (int i = 0; text[i] != '\0'; i++) {
        vga[i] = (unsigned short)text[i] | 0x0F00;
    }

    for (;;) {
        __asm__ volatile ("hlt");
    }
}