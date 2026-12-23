#ifndef SOUND_H
#define SOUND_H

typedef unsigned char u8;

typedef struct {
    u8 timer;   /* Counts down at 60 Hz; beeps while > 0 */
} sound;

void sound_init(sound *s);
void sound_set(sound *s, u8 value);
u8   sound_get(const sound *s);
void sound_tick(sound *s);
int  sound_is_playing(const sound *s);

#endif