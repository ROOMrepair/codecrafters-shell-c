#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "utils.h"

#define CMD_BUF_SIZE 512
#define WORD_BUF_SIZE 64

typedef struct command {
  char* cmd;
  void* opt;
} COMMAND;

int main(int argc, char* argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  char cmd_buf[CMD_BUF_SIZE] = {0};
  char word_buf[WORD_BUF_SIZE] = {0};
  bool shell_running = true;

  while (shell_running) {
    printf("$ ");
    if (fgets(cmd_buf, CMD_BUF_SIZE, stdin) == NULL) {
      return 1;
    }
    if (!chop_by_delim(cmd_buf, word_buf, WORD_BUF_SIZE, ' ')) {
      return 1;
    }
    printf("%s: command not found\n", word_buf);
  }

  return 0;
}
