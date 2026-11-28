#include "bullet.h"
#include <SDL3_image/SDL_image.h>

static void handle_tick(game_task *self);

game_task *bullet(float x, float y, float dx, float dy) {
	game_task *self = new_game_task();
	if (self == NULL) return NULL;
	self->on_tick = handle_tick;

	self->sprite = new_game_sprite();
	if (self->sprite == NULL) return NULL;
	self->sprite->rect.x = x;
	self->sprite->rect.y = y;

	bullet_state *state = calloc(sizeof(bullet_state), 1);
	if (state == NULL) return NULL;
	self->data = state;
	state->dx = dx;
	state->dy = dy;

	return self;
}

static void handle_tick(game_task *self) {
	bullet_state *state = self->data;
	SDL_FRect *rect = &self->sprite->rect;
	
	bool vertical = state->dy > state->dx;
	SDL_FRect rect = {rect->x, rect->y, vertical ? 2 : 8, vertical ? 8 : 2};
	SDL_SetRenderDrawColor(self->game->renderer, 0, 0, 0, 255);
	SDL_RenderFillRect(self->game->renderer, &rect);

	rect->x += state->dx;
	rect->y += state->dy;
}
