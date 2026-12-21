#include <SDL3/SDL.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "effects/fire.h"
#include "effects/rain.h"
#include "effects/thunder.h"
#include "effects/vhs.h"
#include "framebuffer.h"

#define WINDOW_SCALE 4
#define TARGET_FPS 60

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
} App;

typedef struct {
    const char *name;
    bool (*init)(void);
    void (*update)(void);
    void (*draw)(void);
} Effect;

static const Effect effects[] = {
    {"fire", fire_init, fire_update, fire_draw},
    {"thunder", thunder_init, thunder_update, thunder_draw},
    {"rain", rain_init, rain_update, rain_draw},
    {"vhs", vhs_init, vhs_update, vhs_draw},
};
#define EFFECT_COUNT (sizeof(effects) / sizeof(effects[0]))

static const Effect *find_effect(const char *name) {
    for (size_t i = 0; i < EFFECT_COUNT; i++) {
        if (strcmp(name, effects[i].name) == 0) {
            return &effects[i];
        }
    }
    return nullptr;
}

static void print_usage(const char *prog) {
    fprintf(stderr, "Usage: %s [effect]\n effects:", prog);
    for (size_t i = 0; i < EFFECT_COUNT; i++) {
        fprintf(stderr, " %s", effects[i].name);
    }
    fprintf(stderr, "\n");
}

static bool app_init(App *app) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }

    app->window =
        SDL_CreateWindow("SDL Framebuffer", WIDTH * WINDOW_SCALE, HEIGHT * WINDOW_SCALE, 0);
    if (app->window == nullptr) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        return false;
    }

    app->renderer = SDL_CreateRenderer(app->window, nullptr);
    if (app->renderer == nullptr) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        return false;
    }

    app->texture = SDL_CreateTexture(app->renderer, SDL_PIXELFORMAT_XRGB8888,
                                     SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
    if (app->texture == nullptr) {
        fprintf(stderr, "SDL_CreateTexture failed: %s\n", SDL_GetError());
        return false;
    }

    SDL_SetTextureScaleMode(app->texture, SDL_SCALEMODE_NEAREST);
    return true;
}

static void app_quit(App *app) {
    if (app->texture != nullptr)
        SDL_DestroyTexture(app->texture);
    if (app->renderer != nullptr)
        SDL_DestroyRenderer(app->renderer);
    if (app->window != nullptr)
        SDL_DestroyWindow(app->window);
    SDL_Quit();
}

static bool handle_events(void) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT)
            return false;
        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
            return false;
    }
    return true;
}

static void app_present(App *app) {
    SDL_UpdateTexture(app->texture, nullptr, framebuffer, WIDTH * sizeof(uint32_t));
    SDL_RenderClear(app->renderer);
    SDL_RenderTexture(app->renderer, app->texture, nullptr, nullptr);
    SDL_RenderPresent(app->renderer);
}

static void wait_for_next_frame(uint64_t frame_start) {
    const double target = 1.0 / TARGET_FPS;
    uint64_t now = SDL_GetPerformanceCounter();
    double elapsed = (double)(now - frame_start) / (double)SDL_GetPerformanceFrequency();
    if (elapsed < target) {
        SDL_Delay((Uint32)((target - elapsed) * 1000.0));
    }
}

int main(int argc, char *argv[]) {
    const Effect *effect = &effects[0];
    if (argc == 2) {
        effect = find_effect(argv[1]);
    }
    if (argc > 2 || effect == nullptr) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    App app = {};
    if (!app_init(&app) || !effect->init()) {
        app_quit(&app);
        return EXIT_FAILURE;
    }

    while (handle_events()) {
        uint64_t frame_start = SDL_GetPerformanceCounter();

        effect->update();
        effect->draw();
        app_present(&app);

        wait_for_next_frame(frame_start);
    }

    app_quit(&app);
    return EXIT_SUCCESS;
}
