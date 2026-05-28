#include "global.h"
#include <thread>

using namespace std;

SDL_Color colors[10][10] = {};
sem_t mutex;

int main() {

  sem_init(&mutex, 0, 1);

  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    std::cout << "SDL could not initialize! SDL_Error: " << SDL_GetError()
              << std::endl;
    return 1;
  }

  SDL_Window *window =
      SDL_CreateWindow("SDL2 Window", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
  if (!window) {
    std::cout << "Window could not be created! SDL_Error: " << SDL_GetError()
              << std::endl;
    SDL_Quit();
    return 1;
  }

  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer) {
    std::cout << "Renderer could not be created! SDL_Error: " << SDL_GetError()
              << std::endl;
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  bool running = true;
  SDL_Event event;

  for (int row = 0; row < 10; row++) {
    for (int col = 0; col < 10; col++) {
      colors[row][col] = {(Uint8)(row * 25), (Uint8)(col * 25),
                          (Uint8)((row + col) * 12), 255};
    }
  }

  const int CELL_W = 800 / 10;
  const int CELL_H = 600 / 10;

  std::thread net_thread([]() {
    while (true) {
      //client_connection();
      SDL_Delay(100); // poll server every 100ms
    }
  });
  net_thread.detach();

  while (running) {

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT)
        running = false;
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    for (int row = 0; row < 10; row++) {
      for (int col = 0; col < 10; col++) {

        sem_wait(&mutex);
        SDL_Color c = colors[row][col];
        sem_post(&mutex);
        SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);

        SDL_Rect rect = {col * CELL_W, row * CELL_H, CELL_W, CELL_H};
        SDL_RenderFillRect(renderer, &rect);
      }
    }

    SDL_RenderPresent(renderer);
  }
  sem_close(&mutex);
  sem_destroy(&mutex);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
