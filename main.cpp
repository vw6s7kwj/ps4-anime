// Prototype: episode list + placeholder player (SDL2, software renderer)
#include <SDL2/SDL.h>
#include <stdio.h>

static const int EPISODES = 6;

static void box(SDL_Renderer* r, int x, int y, int w, int h, Uint8 R, Uint8 G, Uint8 B) {
    SDL_Rect rc = {x, y, w, h};
    SDL_SetRenderDrawColor(r, R, G, B, 255);
    SDL_RenderFillRect(r, &rc);
}

// seven-segment digit, so no font library is needed
static void digit(SDL_Renderer* r, int d, int x, int y) {
    static const int m[10] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
    static const int s[7][4] = {{0,0,40,8},{32,0,8,36},{32,36,8,36},{0,64,40,8},
                                {0,36,8,36},{0,0,8,36},{0,32,40,8}};
    for (int i = 0; i < 7; i++)
        if (m[d] & (1 << i)) box(r, x + s[i][0], y + s[i][1], s[i][2], s[i][3], 255, 255, 255);
}

int main(int, char**) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) {
        printf("SDL error: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window* win = SDL_CreateWindow("Anime", SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED, 1920, 1080, 0);
    if (!win) return 1;
    SDL_Renderer* r = SDL_CreateSoftwareRenderer(SDL_GetWindowSurface(win));
    if (!r) return 1;
    SDL_GameController* pad = SDL_GameControllerOpen(0);

    int sel = 0, progress = 0;
    bool playing = false, running = true;
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
            if (e.type != SDL_CONTROLLERBUTTONDOWN) continue;
            int b = e.cbutton.button;
            if (!playing) {
                if (b == SDL_CONTROLLER_BUTTON_DPAD_DOWN) sel = (sel + 1) % EPISODES;
                if (b == SDL_CONTROLLER_BUTTON_DPAD_UP) sel = (sel + EPISODES - 1) % EPISODES;
                if (b == SDL_CONTROLLER_BUTTON_A) { playing = true; progress = 0; } // Cross
            } else if (b == SDL_CONTROLLER_BUTTON_B) playing = false;              // Circle
        }
        box(r, 0, 0, 1920, 1080, 15, 15, 25);
        if (!playing) {
            for (int i = 0; i < EPISODES; i++) {
                int y = 90 + i * 155;
                box(r, 460, y, 1000, 120, i == sel ? 230 : 50, 50, i == sel ? 90 : 70);
                digit(r, i + 1, 940, y + 24);
            }
        } else {
            digit(r, sel + 1, 940, 450);
            progress = (progress + 3) % 1600;
            box(r, 160, 900, 1600, 20, 60, 60, 60);
            box(r, 160, 900, progress, 20, 230, 50, 90);
        }
        SDL_RenderPresent(r);
        SDL_UpdateWindowSurface(win);
        SDL_Delay(16);
    }
    if (pad) SDL_GameControllerClose(pad);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
