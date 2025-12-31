#include <ncurses.h>
#include <string.h>
#include "types.h"
#include "constants.h"

void render(const state_t *state) {
  erase();

  int max_x, max_y;
  getmaxyx(stdscr, max_y, max_x);

  for (int i = state->scroll_offset;
       i < state->scroll_offset + max_y - STATUS_BAR_HEIGHT -
               FILE_INFO_HEIGHT &&
       i < state->nlines;
       i++) {
    attron(A_DIM);
    printw("%4d ", i + 1);
    attroff(A_DIM);

    printw("%s\n", state->buffer[i]);
  }

  char position_text[50];

  sprintf(position_text, "Ln %d Col %d", state->curr_line + 1,
          state->curr_col + 1);

  attron(A_REVERSE);
  move(max_y - STATUS_BAR_HEIGHT - FILE_INFO_HEIGHT, 0);
  for (int i = 0; i < max_x; i++) {
    addch(' ');
  }
  mvprintw(max_y - STATUS_BAR_HEIGHT - FILE_INFO_HEIGHT, 1, "%s",
           strlen(state->filepath) > 0 ? state->filepath : "[No name]");
  mvprintw(max_y - STATUS_BAR_HEIGHT - FILE_INFO_HEIGHT,
           max_x - strlen(position_text) - 1, "%s", position_text);
  attroff(A_REVERSE);

  attron(A_BOLD);
  move(max_y - STATUS_BAR_HEIGHT, 0);

  int y = max_y - STATUS_BAR_HEIGHT;
  int x = 1;

  if (state->mode == COMMAND) {
    mvaddch(y, x, ':');
  } else if (state->mode == INSERT) {
    mvprintw(y, x, "-- INSERT --");
  } else if (strlen(state->msg) > 0) {
    mvprintw(y, x, "%s", state->msg);
  }

  attroff(A_BOLD);

  move(state->curr_line - state->scroll_offset, state->curr_col + GUTTER_WIDTH);

  refresh();
}
