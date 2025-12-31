#include <ncurses.h>
#include <string.h>
#include "editor.h"
#include "types.h"
#include "file_io.h"
#include "render.h"

int main(int argc, char *argv[]) {
  state_t state = {.curr_col = 0,
                   .curr_line = 0,
                   .buffer = {0},
                   .nlines = 1,
                   .mode = NORMAL,
                   .closed = 0,
                   .scroll_offset = 0,
                   .filepath = "",
                   .msg = ""};

  if (argc > 1) {
    load_file(&state, argv[1]);
  }

  set_escdelay(25);
  initscr();
  noecho();
  raw();
  keypad(stdscr, TRUE);
  render(&state);

  int input;

  while (!state.closed) {
    switch (state.mode) {
    case COMMAND: {
      command_t command = get_command();
      handle_command(&state, &command);
    } break;
    case INSERT:
    case NORMAL:
      input = getch();

      switch (input) {
      case KEY_LEFT:
        handle_move_left(&state);
        break;
      case KEY_RIGHT:
        handle_move_right(&state);
        break;
      case KEY_UP:
        handle_move_up(&state);
        break;
      case KEY_DOWN:
        handle_move_down(&state);
        break;
      default:
        if (state.mode == INSERT)
          handle_insert_mode_input(&state, input);
        else if (state.mode == NORMAL)
          handle_normal_mode_input(&state, input);
        break;
      }
      break;
    }

    render(&state);
  }

  endwin();

  return 0;
}
