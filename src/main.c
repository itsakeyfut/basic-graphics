#include <SDL3/SDL.h>

#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_timer.h>
#include <stdio.h>
#include <stdlib.h>

#include "framebuffer.h"

#define WINDOW_SCALE 4
#define TARGET_FPS 60

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
} App;

static bool app_init(App *app) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL_Init failed: %s \n", SDL_GetError());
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

int main(void) {
    App app = {};
    if (!app_init(&app)) {
        app_quit(&app);
        return EXIT_FAILURE;
    }

    int dot_x = 0;

    while (handle_events()) {
        uint64_t frame_start = SDL_GetPerformanceCounter();

        clear_framebuffer(0x2A2A2A);
        put_pixel(dot_x, HEIGHT / 2, 0x00FF00);
        dot_x = (dot_x + 1) % WIDTH;

        app_present(&app);

        wait_for_next_frame(frame_start);
    }

    app_quit(&app);
    return EXIT_SUCCESS;
}
