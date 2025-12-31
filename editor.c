#include <ncurses.h>
#include <ctype.h>
#include <string.h> 
#include "editor.h"
#include "types.h"
#include "constants.h"
#include "file_io.h"

void handle_scroll_down(state_t *state) {
  int max_y = getmaxy(stdscr);

  if (state->curr_line - state->scroll_offset ==
      max_y - 1 - STATUS_BAR_HEIGHT - FILE_INFO_HEIGHT) {
    state->scroll_offset++;
  }
}

void handle_scroll_up(state_t *state) {
  if (state->curr_line == state->scroll_offset && state->scroll_offset > 0) {
    state->scroll_offset--;
  }
}

void handle_input(state_t *state, int input) {
  if (!isprint(input))
    return;

  char *curr_line_str = state->buffer[state->curr_line];

  for (int i = strlen(curr_line_str) + 1; i > state->curr_col; i--) {
    curr_line_str[i] = curr_line_str[i - 1];
  }

  curr_line_str[state->curr_col] = input;
  state->curr_col++;
}

void handle_move_down(state_t *state) {
  int curr_line = state->curr_line;

  if (curr_line >= state->nlines - 1)
    return;

  handle_scroll_down(state);

  int next_line_len = strlen(state->buffer[curr_line + 1]);

  state->curr_line++;
  if (state->curr_col > next_line_len) {
    state->curr_col = next_line_len;
  }
}

void handle_move_up(state_t *state) {
  int curr_line = state->curr_line;

  if (state->curr_line == 0)
    return;

  int prev_line_len = strlen(state->buffer[curr_line - 1]);

  handle_scroll_up(state);

  state->curr_line--;
  if (state->curr_col > prev_line_len) {
    state->curr_col = prev_line_len;
  }
}

void handle_move_right(state_t *state) {
  int curr_line_len = strlen(state->buffer[state->curr_line]);

  if (state->curr_col < curr_line_len) {
    state->curr_col++;
  }
}

void handle_move_left(state_t *state) {
  if (state->curr_col > 0) {
    state->curr_col--;
  }
}

void handle_newline(state_t *state) {
  for (int i = state->nlines; i > state->curr_line + 1; i--) {
    char *line_str = state->buffer[i];
    char *prev_line_str = state->buffer[i - 1];

    strcpy(line_str, prev_line_str);
  }

  char *curr_line_str = state->buffer[state->curr_line];
  char *newline_str = state->buffer[state->curr_line + 1];

  strcpy(newline_str, curr_line_str + state->curr_col);
  curr_line_str[state->curr_col] = '\0';

  handle_scroll_down(state);

  state->curr_line++;
  state->nlines++;
  state->curr_col = 0;
}

void handle_erase(state_t *state) {
  int curr_line = state->curr_line;
  int curr_col = state->curr_col;

  if (curr_col > 0) {
    int curr_line_len = strlen(state->buffer[curr_line]);

    for (int i = curr_col - 1; i < curr_line_len; i++) {
      state->buffer[curr_line][i] = state->buffer[curr_line][i + 1];
    }

    state->curr_col--;
  } else if (curr_line > 0) {
    char *prev_line_str = state->buffer[curr_line - 1];
    state->curr_col = strlen(prev_line_str);
    char *curr_line_str = state->buffer[curr_line];
    strcat(prev_line_str, curr_line_str);

    for (int i = curr_line; i < state->nlines - 1; i++) {
      char *line_str = state->buffer[i];
      char *next_line_str = state->buffer[i + 1];
      strcpy(line_str, next_line_str);
    }

    handle_scroll_up(state);

    state->curr_line--;
    state->nlines--;
  }
}

command_t get_command(void) {
  char input[500];
  int max_y = getmaxy(stdscr);

  echo();
  move(max_y - STATUS_BAR_HEIGHT, 2);
  refresh();
  getstr(input);
  noecho();

  command_t command = {.arg = "", .action = UNKNOWN};
  char action_ch = '\0';

  if (sscanf(input, "%c %s", &action_ch, command.arg) > 0) {
    switch (action_ch) {
    case 'w':
      command.action = WRITE;
      break;
    case 'q':
      command.action = QUIT;
      break;
    default:
      break;
    }
  }

  return command;
}

void handle_command(state_t *state, command_t *command) {
  switch (command->action) {
  case QUIT:
    state->closed = 1;
    break;
  case WRITE:
    handle_save(state, command->arg);
    break;
  case UNKNOWN:
  default:
    break;
  }

  state->mode = NORMAL;
}

void handle_normal_mode_input(state_t *state, int input) {
  switch (input) {
  case 'i':
    strcpy(state->msg, "");
    state->mode = INSERT;
    break;
  case ':':
    strcpy(state->msg, "");
    state->mode = COMMAND;
    break;
  default:
    break;
  }
}

void handle_insert_mode_input(state_t *state, int input) {
  switch (input) {
  case 8:
  case 127:
  case KEY_BACKSPACE:
    handle_erase(state);
    break;
  case '\n':
  case KEY_ENTER:
    handle_newline(state);
    break;
  case 27:
    state->mode = NORMAL;
    break;
  default:
    handle_input(state, input);
    break;
  }
}
