#include "sound.h"

void sound_init(sound *s) {
    s->timer = 0;
}

void sound_set(sound *s, u8 value) {
    s->timer = value;
}

u8 sound_get(const sound *s) {
    return s->timer;
}

void sound_tick(sound *s) { //Update the sound timer, called at 60 Hz
    if (s->timer > 0) {
        s->timer--;
    }
}

int sound_is_playing(const sound *s) { //Returns 1 when beeping
    return s->timer > 0;
}