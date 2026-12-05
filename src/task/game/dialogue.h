#ifndef DIALOGUE_H
#define DIALOGUE_H
#include "../../core/game.h"

typedef struct {
        bool key_down;
        int len;
        int idx;
        char **text;
} dialogue_state;

game_task *dialogue(char **diag_text, int diag_len);
#endif
