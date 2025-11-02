#include "../cpu/isr.h"
#include "../drivers/screen.h"
#include "../drivers/keyboard.h"
#include "kernel.h"
#include "../libc/string.h"

void kernel_main() {
    clear_screen();

    isr_install();
    irq_install();

    kprint("Type something, it will go through the kernel\n"
        "Type END to halt the CPU\n> ");

    keyboard_set_mode(KEYBOARD_MODE_TERMINAL_HIDDEN);
}

void user_input(char *input) {
    if (strcmp(input, "END") == 0) {
        kprint("Stopping the CPU. Bye!\n");
        asm volatile("hlt");
    }

    if (strcmp(input, "CLEAR") == 0) {
        clear_screen();
        goto userinput_setup_prompt;
    }

    if (strcmp(input, "SM") == 0) {
        keyboard_set_mode(KEYBOARD_MODE_TERMINAL);
    }
    
    if (strcmp(input, "HM") == 0) {
        keyboard_set_mode(KEYBOARD_MODE_TERMINAL_HIDDEN);
    }

    
    kprint("You said: ");
    kprint(input);
    kprint("\n");

userinput_setup_prompt:
    kprint("> ");
}
