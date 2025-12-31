#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include "types.h"

void handle_save(state_t *state, char *filepath) {
  FILE *file = NULL;
  char finalpath[PATH_MAX];

  if (strlen(filepath) > 0) {
    strcpy(finalpath, filepath);
  } else if (strlen(state->filepath) > 0) {
    strcpy(finalpath, state->filepath);
  } else {
    strcpy(state->msg, "Err: No file specified");
    return;
  }

  file = fopen(finalpath, "w");

  if (file == NULL) {
    strcpy(state->msg, "Err: Failed Opening file");
    return;
  }

  for (int i = 0; i < state->nlines; i++) {
    fprintf(file, "%s\n", state->buffer[i]);
  }

  fclose(file);

  char abspath[PATH_MAX];
  char *res = realpath(finalpath, abspath);

  strcpy(state->filepath, res ? abspath : finalpath);

  sprintf(state->msg, "Saved %s", state->filepath);
}

void load_file(state_t *state, char *filepath) {
  char abspath[PATH_MAX];
  char *res = realpath(filepath, abspath);

  if (!res) {
    strcpy(state->filepath, filepath);
    return;
  }

  strcpy(state->filepath, abspath);

  FILE *file;
  file = fopen(filepath, "r");

  if (file == NULL) {
    strcpy(state->msg, "Err: Failed loading file");
    return;
  }

  int i = 0;
  while (fgets(state->buffer[i], sizeof(state->buffer[0]), file)) {
    int line_len = strlen(state->buffer[i]);

    if (line_len > 0 && state->buffer[i][line_len - 1] == '\n') {
      state->buffer[i][line_len - 1] = '\0';
    }

    i++;
  }

  fclose(file);

  state->nlines = i > 0 ? i : 1;
}
