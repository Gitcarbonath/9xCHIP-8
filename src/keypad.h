#ifndef KEYPAD_H
#define KEYPAD_H

#define COUNT 16

typedef unsigned char u8;

typedef struct {
    u8 keys[COUNT]; // 1 = pressed and 0 = released
} keypad;

void keypad_init(keypad *kp);
void keypad_set(keypad *kp, u8 key, u8 pressed);
u8   keypad_is_pressed(const keypad *kp, u8 key);
int  current_pressed(const keypad *kp);

#endif