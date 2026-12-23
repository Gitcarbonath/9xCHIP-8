#include <string.h>
#include "keypad.h"

void keypad_init(keypad *kp) {
    memset(kp->keys, 0, COUNT);
}

void keypad_set(keypad *kp, u8 key, u8 pressed) {
    kp->keys[key & 0x0F] = pressed ? 1 : 0;
}

u8 keypad_is_pressed(const keypad *kp, u8 key) {
    return kp->keys[key & 0x0F];
}

int current_pressed(const keypad *kp) {
    int i;
    for (i = 0; i < COUNT; i++) {
        if (kp->keys[i]) {
            return i;
        }
    }
    return -1;
}