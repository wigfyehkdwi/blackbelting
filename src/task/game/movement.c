#include "movement.h"

void movement_tick(game_task *self, float speed, bool up, bool down, bool left, bool right) {
	/*if (up != down && left != right) speed /= 2;*/
	speed *= self->game->delta;

	if (up) self->sprite->rect.y -= speed;
	if (down) self->sprite->rect.y += speed;
	if (left) self->sprite->rect.x -= speed;
	if (right) self->sprite->rect.x += speed;
}

void follow_tick(game_task *self, game_task *target, float speed) {
	float sx = self->sprite->rect.x;
	float sy = self->sprite->rect.y;
	float tx = target->sprite->rect.x;
	float ty = target->sprite->rect.y;
	movement_tick(self, speed, ty < sy, ty > sy, tx < sx, tx > sx);
}
