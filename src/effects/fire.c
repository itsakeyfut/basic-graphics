#include "fire.h"
#include "framebuffer.h"

#include <stdint.h>
#include <stdlib.h>

static const uint32_t fire_palette[] = {
    0x070707, 0x1F0707, 0x2F0F07, 0x470F07, 0x571707, 0x671F07, 0x771F07, 0x8F2707,
    0x9F2F07, 0xAF3F07, 0xBF4707, 0xC74707, 0xDF4F07, 0xDF5707, 0xDF5707, 0xD75F07,
    0xD75F07, 0xD7670F, 0xCF6F0F, 0xCF770F, 0xCF7F0F, 0xCF8717, 0xC78717, 0xC78F17,
    0xC7971F, 0xBF9F1F, 0xBF9F1F, 0xBFA727, 0xBFA727, 0xBFAF2F, 0xB7AF2F, 0xB7B72F,
    0xB7B737, 0xCFCF6F, 0xDFDF9F, 0xEFEFC7, 0xFFFFFF};
#define FIRE_PALETTE_SIZE (sizeof(fire_palette) / sizeof(fire_palette[0]))
#define FIRE_MAX_HEAT ((uint8_t)(FIRE_PALETTE_SIZE - 1))

static uint8_t fire_heat[WIDTH * HEIGHT];

bool fire_init(void) {
    for (int x = 0; x < WIDTH; x++) {
        fire_heat[(HEIGHT - 1) * WIDTH + x] = FIRE_MAX_HEAT;
    }
    return true;
}

void fire_update(void) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 1; y < HEIGHT; y++) {
            int r = rand() % 4;
            int dst_x = x - r + 1;
            if (dst_x < 0 || dst_x >= WIDTH) 
                continue;

            uint8_t heat = fire_heat[y * WIDTH + x];
            uint8_t decay = (uint8_t)(rand() & 1);
            fire_heat[(y - 1) * WIDTH + dst_x] = (heat > decay) ? (uint8_t)(heat - decay) : 0;
        }
    }
}

void fire_draw(void) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            put_pixel(x, y, fire_palette[fire_heat[y * WIDTH + x]]);
        }
    }
}
