#include "player.h"
#include "game_mgr.h"
#include "weapon.h"
#include "adapter.h"

typedef struct {
	/* key states */
	bool up;
	bool down;
	bool left;
	bool right;
} player_data;

static int handle_spawn(game_task *self);
static void handle_tick(game_task *self);
static void handle_event(game_task *self);
static void handle_free(game_task *self);
static void handle_key(player_data *data, key_mappings *keys, Uint32 key, bool state);

game_task *player(float x, float y) {
	game_task *self = new_game_task();
	if (self == NULL) return NULL;
	self->magic = PLAYER_MAGIC;
	self->on_spawn = handle_spawn;
	self->on_tick = handle_tick;
	self->on_event = handle_event;
	self->free = handle_free;
	self->data = calloc(sizeof(player_data), 1);
	if (self->data == NULL) return NULL;

	game_adapter *adapter = new_game_adapter();
	if (adapter == NULL) return NULL;
	adapter->mortality = calloc(sizeof(mortal_state), 1);
	if (adapter->mortality == NULL) return NULL;
	adapter->mortality->max_health = adapter->mortality->health = 40.0;
	self->adapter = adapter;

	self->sprite = new_game_sprite();
	if (self->sprite == NULL) return NULL;

	game_move(self, x, y);
	return self;
}

static int handle_spawn(game_task *self) {
	if (game_load_sprite(self, "res/game/player_a.png")) return -1;
	game_set_pixelart(self);
	game_scale(self, 4, 4);

	game_task *mgr = self->game->manager;
	game_services *svc = mgr->data;
	svc->player = self;

	game_adapter *adapter = self->adapter;
	adapter->weapon = weapon(&weapon_sword);
	if (game_spawn(self, adapter->weapon)) return -1;

	return 0;
}

static void handle_tick(game_task *self) {
	self->z = -69;
	player_data *data = self->data;
	game_adapter *adapter = self->adapter;

	mortal_tick(self, adapter->mortality);

	/* movement (very basic for now) */
	if (data->up) self->sprite->rect.y -= self->game->delta*0.63;
	if (data->down) self->sprite->rect.y += self->game->delta*0.63;
	if (data->left) self->sprite->rect.x -= self->game->delta*0.63;
	if (data->right) self->sprite->rect.x += self->game->delta*0.63;

	/* move the camera */
	int win_w = 0;
	int win_h = 0;
	SDL_GetWindowSize(self->game->window, &win_w, &win_h);
	self->game->camera.x = SDL_clamp(self->game->camera.x + win_w/2, self->sprite->rect.x - 100, self->sprite->rect.x + 100) - win_w/2;
	self->game->camera.y = SDL_clamp(self->game->camera.y + win_h/2, self->sprite->rect.y - 100, self->sprite->rect.y + 100) - win_h/2;

	game_draw(self);
}

static void handle_event(game_task *self) {
	game_services *svc = self->game->manager->data;
	if (self->game->event.type == SDL_EVENT_KEY_DOWN) handle_key(self->data, &svc->keys, ((SDL_KeyboardEvent *)&self->game->event)->key, true);
	else if (self->game->event.type == SDL_EVENT_KEY_UP) handle_key(self->data, &svc->keys, ((SDL_KeyboardEvent *)&self->game->event)->key, false);
}

static void handle_key(player_data *data, key_mappings *keys, Uint32 key, bool state) {
	if (key == keys->up) data->up = state;
	else if (key == keys->down) data->down = state;
	else if (key == keys->left) data->left = state;
	else if (key == keys->right) data->right = state;
}

static void handle_free(game_task *self) {
	game_services *svc = self->game->manager->data;
	svc->player = NULL;
}
