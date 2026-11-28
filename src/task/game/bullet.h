#include "../../core/game.h"

typedef struct {
	float x;
	float y;
	float dx;
	float dy;
} bullet_state;

game_task *bullet(float x, float y);
