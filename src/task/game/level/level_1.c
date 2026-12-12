#include "level_1.h"
#include "../player.h"
#include "../enemy.h"
#include "../sign.h"
#include "../literal.h"
#include "../tiles.h"

static int handle_spawn(game_task *self);

SDL_FRect lvl_hitboxes[] = {
	/* outer walls */
	{0, 0, 8, 529},
	{693, 0, 8, 529},
	{8, 0, 685, 8},
	{8, 521, 685, 8},

	/* upper left room wall */
	{296, 8, 8, 95},
	{296, 165, 8, 58},

	/* lower room walls */
	{8, 223, 582, 8},
	{652, 223, 41, 8},
	{206, 231, 8, 108},
	{206, 401, 8, 120}
};

static char *sign_text[] = {
	"Welcome to Ninja Adventure!",
	"Use the arrow keys to move, and space to shoot.",
	"Have fun!"
};

game_task *new_level_1() {
	game_task *self = new_game_task();
	if (self == NULL) return NULL;

	self->on_spawn = handle_spawn;
	return self;
}

static int handle_spawn(game_task *self) {
	/* updating the current level is now carried out by game_mgr.c */
	if (game_spawn(self, tiled_img(0, 0, "res/game/sky.png"))) return -1;
	if (game_spawn(self, literal_img(0, 0, 1, 1, lvl_hitboxes, 10, "res/levels/level_1.png"))) return -1;
	if (game_spawn(self, player(16, 16))) return -1;
	if (game_spawn(self, enemy(80, 16))) return -1;
	if (game_spawn(self, sign(6, 9, sign_text, 3))) return -1;
	return 0;
}

/*int save_to_disk(FILE *dest) {
	fprintf(dest, "%d", enemy_data->state);
}

int load_from_disk(FILE *dest) {
	fscanf(dest, "%d", &enemy_data->state);
}*/
