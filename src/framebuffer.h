#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <stdint.h>

#define WIDTH 320
#define HEIGHT 200

extern uint32_t framebuffer[WIDTH * HEIGHT];

void put_pixel(int x, int y, uint32_t color);
void clear_framebuffer(uint32_t color);

#endif
