#include <stdint.h>

void init_keyboard();

enum keyboard_mode {
    KEYBOARD_MODE_NONE,
    KEYBOARD_MODE_TERMINAL,
    KEYBOARD_MODE_TERMINAL_HIDDEN,
};

void keyboard_set_mode(enum keyboard_mode mode);