#pragma once
#include <limits.h>

typedef enum Mode { NORMAL, INSERT, COMMAND } editor_mode_t;

typedef struct State {
  char buffer[1000][80];
  char filepath[PATH_MAX];
  char msg[100];
  int curr_line;
  int curr_col;
  int nlines;
  editor_mode_t mode;
  int closed;
  int scroll_offset;
} state_t;
