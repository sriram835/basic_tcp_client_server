#include "global.h"

void change_color(SDL_Color colors[10][10], int index, SDL_Color color) {
  int row = index / 10;
  int col = index % 10;
  sem_wait(&mutex);
  colors[row][col] = color;
  sem_post(&mutex);
}
