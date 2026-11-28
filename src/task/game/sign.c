#include "game_mgr.h"
#include <SDL3_image/SDL_image.h>

static int handle_spawn(game_task *self);
static void handle_tick(game_task *self);
static void handle_event(game_task *self);

game_task *sign(float x, float y) {
	game_task *self = new_game_task();
	if (self == NULL) return NULL;
	self->on_spawn = handle_spawn;
	self->on_tick = handle_tick;
	self->on_event = handle_event;

	self->sprite = new_game_sprite();
	if (self->sprite == NULL) return NULL;
	self->sprite->rect.x = x;
	self->sprite->rect.y = y;

	return self;
}

static int handle_spawn(game_task *self) {
	self->sprite->texture = IMG_LoadTexture(self->game->renderer, "res/game/sign.png");
	if (self->sprite->texture == NULL) return -1;
	game_scale(self, 4, 4);

	return 0;
}

static void handle_tick(game_task *self) {
	game_draw(self);
}

static void handle_event(game_task *self) {
	game_task *mgr = self->game->manager;
	game_services *svc = mgr->data;
	if (svc->dialogue == NULL && svc->player != NULL && game_is_touching_sprite(self, svc->player->sprite)) {
		//game_spawn(mgr, dialogue(placeholder_text, 2));
	}
}
