#include "game_mgr.h"
#include <SDL3_image/SDL_image.h>

static void handle_tick(game_task *self);

game_task *bullet(float x, float y) {
	game_task *self = new_game_task();
	if (self == NULL) return NULL;
	self->on_tick = handle_tick;

	self->sprite = new_game_sprite();
	if (self->sprite == NULL) return NULL;
	self->sprite->rect.x = x;
	self->sprite->rect.y = y;

	return self;
}

static void handle_tick(game_task *self) {
	bullet_state *state = self->data;
	
	bool vertical = state->dy > state->dx;
	SDL_FRect rect = {state->x, state->y, vertical ? 2 : 8, vertical ? 8 : 2};
	SDL_SetRenderDrawColor(task->game->renderer, 0, 0, 0, 255);
	SDL_RenderFillRect(task->game->renderer, &rect);

	

	state->x += state->dx;
	state->y += state->dy;
}
