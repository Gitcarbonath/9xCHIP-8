#ifndef DISPLAY_H
#define DISPLAY_H

#define WIDTH  64
#define HEIGHT 32
#define DIM   (WIDTH * HEIGHT)

#define COLOR_OFF 0x00000000
#define COLOR_ON  0x00FFFFFF

typedef unsigned char  u8;
typedef unsigned int   u32;

typedef struct {
    u32 pixels[DIM]; // 0x00000000 = off, 0x00FFFFFF = on
    int draw_flag;            // 1 when screen changed and needs to repaint
} display;

void display_init(display *d);
void display_clear(display *d);
u8   display_draw_sprite(display *d, u8 x, u8 y, const u8 *sprite, u8 height);

#endif