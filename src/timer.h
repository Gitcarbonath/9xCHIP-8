#ifndef TIMER_H
#define TIMER_H

typedef unsigned char u8;

typedef struct {
    u8 delay;   // Counts down at 60 Hz and R/W by CPU
} timer;

void timer_init(timer *t);
void timer_set(timer *t, u8 value);
u8   timer_get(const timer *t);
void timer_tick(timer *t);

#endif