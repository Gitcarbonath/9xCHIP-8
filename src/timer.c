#include "timer.h"

void timer_init(timer *t) {
    t->delay = 0;
}

void timer_set(timer *t, u8 value) {
    t->delay = value;
}

u8 timer_get(const timer *t) {
    return t->delay;
}

void timer_tick(timer *t) { //Update the sound timer, called at 60 Hz
    if (t->delay > 0) {
        t->delay--;
    }
}