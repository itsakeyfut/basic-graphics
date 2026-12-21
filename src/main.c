#include <SDL3/SDL.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
} App;

static bool app_init(App *app) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL_Init failed: %s \n", SDL_GetError());
        return false;
    }

    app->window = SDL_CreateWindow("SDL Framebuffer", 1280, 800, 0);
    if (app->window == nullptr) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        return false;
    }

    app->renderer = SDL_CreateRenderer(app->window, nullptr);
    if (app->renderer == nullptr) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

static void app_quit(App *app) {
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

int main(void) {
    App app = {};
    if (!app_init(&app)) {
        app_quit(&app);
        return EXIT_FAILURE;
    }

    while (handle_events()) {
        SDL_RenderClear(app.renderer);
        SDL_RenderPresent(app.renderer);
    }

    app_quit(&app);
    return EXIT_SUCCESS;
}
