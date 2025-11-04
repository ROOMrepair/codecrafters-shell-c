#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"

const char* delim = " ";

int main(int argc, char* argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  char cmd_buf[CMD_BUF_SIZE] = {0};
  char word_buf[WORD_BUF_SIZE] = {0};

  int cmd_token_count = 0;
  char* token;

  while (true) {
    printf("$ ");
    if (fgets(cmd_buf, CMD_BUF_SIZE, stdin) == NULL) {
      return 1;
    }

    cmd_buf[strcspn(cmd_buf, "\n")] = 0;
    token = strtok(cmd_buf, delim);
    if (token == NULL) continue;
    if (strcmp(token, "exit") == 0) {
      token = strtok(NULL, delim);
      // expected return number
      if (!token) {
        return 1;
      }

      int exitcode = atoi(token);
      return exitcode;

    } else {
      printf("%s: command not found\n", token);
    }
  }

  return 0;
}
