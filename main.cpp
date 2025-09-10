#include <SDL.h>
#include <string>
#include <iostream>

struct Button {
    SDL_Rect rect;
    std::string label;
    bool hovered = false;
    bool pressed = false;
};

struct InputField {
    SDL_Rect rect;
    std::string text;
    bool active = false;
};

void RenderText(SDL_Renderer* renderer, const std::string& text, int x, int y) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_Rect textRect = {x, y, 50, 20};
    SDL_RenderFillRect(renderer, &textRect);
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("SDL2 Buttons and Input",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 600, 400, SDL_WINDOW_SHOWN);
    if (!window) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        SDL_DestroyWindow(window);
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }

    Button button1 = {{50, 50, 100, 40}, "Button 1"};
    Button button2 = {{200, 50, 100, 40}, "Button 2"};

    InputField input1 = {{50, 150, 200, 30}, ""};
    InputField input2 = {{50, 200, 200, 30}, ""};

    bool running = true;
    SDL_Event e;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = false;
            }
            else if (e.type == SDL_MOUSEBUTTONDOWN) {
                int mx = e.button.x;
                int my = e.button.y;

                if (mx >= input1.rect.x && mx <= input1.rect.x + input1.rect.w &&
                    my >= input1.rect.y && my <= input1.rect.y + input1.rect.h) {
                    input1.active = true;
                } else {
                    input1.active = false;
                }

                if (mx >= input2.rect.x && mx <= input2.rect.x + input2.rect.w &&
                    my >= input2.rect.y && my <= input2.rect.y + input2.rect.h) {
                    input2.active = true;
                } else {
                    input2.active = false;
                }

                if (mx >= button1.rect.x && mx <= button1.rect.x + button1.rect.w &&
                    my >= button1.rect.y && my <= button1.rect.y + button1.rect.h) {
                    std::cout << "Button 1 pressed! Input1: " << input1.text << "\n";
                }

                if (mx >= button2.rect.x && mx <= button2.rect.x + button2.rect.w &&
                    my >= button2.rect.y && my <= button2.rect.y + button2.rect.h) {
                    std::cout << "Button 2 pressed! Input2: " << input2.text << "\n";
                }
            } else if (e.type == SDL_TEXTINPUT) {
                if (input1.active) {
                    input1.text += e.text.text;
                } else if (input2.active) {
                    input2.text += e.text.text;
                }
            } else if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_BACKSPACE) {
                    if (input1.active && !input1.text.empty()) {
                        input1.text.pop_back();
                    } else if (input2.active && !input2.text.empty()) {
                        input2.text.pop_back();
                    }
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0, 122, 204, 255);
        SDL_RenderFillRect(renderer, &button1.rect);
        SDL_RenderFillRect(renderer, &button2.rect);

        RenderText(renderer, button1.label, button1.rect.x + 10, button1.rect.y + 10);
        RenderText(renderer, button2.label, button2.rect.x + 10, button2.rect.y + 10);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &input1.rect);
        SDL_RenderFillRect(renderer, &input2.rect);

        RenderText(renderer, input1.text, input1.rect.x + 5, input1.rect.y + 5);
        RenderText(renderer, input2.text, input2.rect.x + 5, input2.rect.y + 5);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
