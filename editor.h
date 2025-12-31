#pragma once
#include <limits.h>
#include "types.h"

typedef enum Action { QUIT, WRITE, UNKNOWN } action_t;

typedef struct Command {
  char arg[100];
  action_t action;
} command_t;

void handle_scroll_down(state_t *state);
void handle_scroll_up(state_t *state);
void handle_input(state_t *state, int input);
void handle_move_down(state_t *state);
void handle_move_up(state_t *state);
void handle_move_right(state_t *state);
void handle_move_left(state_t *state);
void handle_newline(state_t *state);
void handle_erase(state_t *state);
command_t get_command(void);
void handle_command(state_t *state, command_t *command);
void handle_normal_mode_input(state_t *state, int input);
void handle_insert_mode_input(state_t *state, int input);
