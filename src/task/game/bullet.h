#ifndef BULLET_H
#define BULLET_H
#include "../../core/game.h"

typedef struct {
	float x;
	float y;
	float dx;
	float dy;
} bullet_state;

game_task *bullet(float x, float y);
#endif
