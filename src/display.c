#include <string.h>
#include "display.h"

void display_init(display *d) {
    memset(d->pixels, 0, sizeof(d->pixels));
    d->draw_flag = 0;
}

void display_clear(display *d) { //0x00E0 opcode needs this
    memset(d->pixels, 0, sizeof(d->pixels));
    d->draw_flag = 1;
}

/* Used by opcode 0xDXYN
 * Draws a sprite at coordinate (x, y) that has a width of 8 pixels and a height of N pixels.
 * Each row of 8 pixels is read as bit-coded starting from memory location I;
 * I value doesn't change after the execution of this instruction.
 * As described above, VF is set to 1 if any screen pixels are flipped from set to unset when the sprite is drawn,
 * and to 0 if that doesn't happen
 */
u8 display_draw_sprite(display *d, u8 x, u8 y, const u8 *sprite, u8 height) {
    u8 row, col;
    u8 collision = 0;
    u8 start_x = (u8)(x % WIDTH);
    u8 start_y = (u8)(y % HEIGHT);

    for (row = 0; row < height; row++) {
        u8 sprite_byte = sprite[row];
        int py = start_y + row;

        if (py >= HEIGHT) {
            break; // Clip at bottom edge
        }

        for (col = 0; col < 8; col++) {
            int px = start_x + col;

            if (px >= WIDTH) {
                break; // Clip at right edge
            }

            // Check if the current bit from left to right is 1
            if ((sprite_byte & (0x80 >> col)) != 0) {
                int index = (py * WIDTH) + px;

                if (d->pixels[index] == COLOR_ON) {
                    d->pixels[index] = COLOR_OFF;
                    collision = 1; // Turned off a lit pixel means a collission occurred
                } else {
                    d->pixels[index] = COLOR_ON;
                }
            }
        }
    }

    d->draw_flag = 1;
    return collision;
}