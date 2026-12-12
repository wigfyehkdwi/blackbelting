#include "movement.h"
#include "adapter.h"

static void increment_axis(game_task *task, float *axis, float offset);

static void increment_axis(game_task *task, float *axis, float offset) {
	*axis += offset;
	if (game_is_hit(task)) *axis -= offset;
}

void movement_tick(game_task *self, float speed, bool up, bool down, bool left, bool right) {
	/*if (up != down && left != right) speed /= 2;*/
	speed *= self->game->delta;

	if (up) increment_axis(self, &self->sprite->rect.y, -speed);
	if (down) increment_axis(self, &self->sprite->rect.y, speed);
	if (left) increment_axis(self, &self->sprite->rect.x, -speed);
	if (right) increment_axis(self, &self->sprite->rect.x, speed);

	if (self->adapter != NULL) {
		game_adapter *adapter = self->adapter;
		if (adapter->weapon != NULL && left != right) {
			adapter->weapon->sprite->flip = left ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
		}
	}
}

void follow_tick(game_task *self, game_task *target, float speed) {
	float sx = self->sprite->rect.x;
	float sy = self->sprite->rect.y;
	float tx = target->sprite->rect.x;
	float ty = target->sprite->rect.y;
	movement_tick(self, speed, ty < sy, ty > sy, tx < sx, tx > sx);
}
