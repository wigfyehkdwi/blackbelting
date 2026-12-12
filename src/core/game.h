#ifndef GAME_H
#define GAME_H
#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdlib.h>

#define SIX_SEVEN 6-7+6*7+6+7+6+7

typedef struct game_sprite {
	SDL_FRect rect;
	double angle;
	SDL_FPoint *center;
	SDL_FlipMode flip;
	SDL_Texture *texture;
	bool ui;

	int hitbox_count;
	SDL_FRect *hitboxes;
} game_sprite;

typedef struct game_camera {
	float x;
	float y;
} game_camera;

typedef struct game_task {
	int magic;
	int z;

	int (*on_spawn)(struct game_task *);
	void (*on_event)(struct game_task *);
	void (*on_tick)(struct game_task *);
	void (*free)(struct game_task *);

	struct game_state *game;
	struct game_task *parent;
	game_sprite *sprite;
	void *data;
	void *adapter;

	/* Intrusive linked list */
	struct game_task *prev;
	struct game_task *next;
} game_task;

typedef struct game_state {
	bool exit;
        struct game_task tasks;
	SDL_Event event;
	int ticks;
	int delta;

	/* services */
	game_camera camera;
	game_task *manager;

	SDL_Window *window;
	SDL_Renderer *renderer;
} game_state;

void game_link(game_task *task);
void game_unlink(game_task *task);
void game_shift(game_task *task, int z);
game_task *new_game_task();
int game_spawn(game_task *parent, game_task *task);
void game_kill(game_task *task);
void game_killall(game_task *root);
void game_init(game_state *game);
game_sprite *new_game_sprite();
int game_switch_event(game_task *task, uint32_t event_type, void (*handler)(game_task *));
void game_free(game_task *task);
void game_event(game_state *game);
void game_tick(game_state *game);
void game_tick_all(game_task *self);
int game_load_sprite(game_task *task, char *filepath);
int game_draw(game_task *task);
int game_is_clicked(game_task *task);
bool game_is_touching_sprite(game_task *task, game_sprite *target);
bool game_is_hit(game_task *self);
void game_scale(game_task *task, float scale_x, float scale_y);

inline void game_move(game_task *task, float x, float y) {
	task->sprite->rect.x = x;
	task->sprite->rect.y = y;
}

inline void game_tform(game_task *task, float x, float y, float scale_x, float scale_y) {
	game_move(task, x, y);
	game_scale(task, scale_x, scale_y);
}

inline void game_set_pixelart(game_task *task) {
	SDL_SetTextureScaleMode(task->sprite->texture, SDL_SCALEMODE_PIXELART);
}

inline void game_hitbox_from_sprite(game_task *task) {
	task->sprite->hitbox_count = 1;
	task->sprite->hitboxes = &task->sprite->rect;
}
#endif
