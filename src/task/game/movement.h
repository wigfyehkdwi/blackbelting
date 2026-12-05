#ifndef MOVEMENT_H
#define MOVEMENT_H
#include "game_mgr.h"
void movement_tick(game_task *self, float speed, bool up, bool down, bool left, bool right);
void follow_tick(game_task *self, game_task *target, float speed);
#endif
