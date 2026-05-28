#ifndef GLOBAL_H
#define GLOBAL_H

#include <SDL2/SDL.h>
#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <semaphore.h>
#include <sys/socket.h>
#include <unistd.h>

extern SDL_Color colors[10][10];
extern sem_t mutex;
void change_color(SDL_Color colors[10][10], int index, SDL_Color);
void client_connection();
#endif
