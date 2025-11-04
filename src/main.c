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
  char* rest;

  while (true) {
    printf("$ ");
    if (fgets(cmd_buf, CMD_BUF_SIZE, stdin) == NULL) {
      printf("error while reading cmd\n");
      return 1;
    }

    cmd_buf[strcspn(cmd_buf, "\n")] = 0;
    token = strtok_r(cmd_buf, delim, &rest);

    if (!token) continue;  // 直接回车
    if (strcmp(token, "exit") == 0) {
      token = strtok_r(NULL, delim, &rest);
      // expected return number
      if (!token) {
        return 0;
      }

      int exitcode = atoi(token);
      return exitcode;

    } else if (strcmp(token, "echo") == 0) {
      printf("%s\n", rest);
    } else {
      printf("%s: command not found\n", token);
    }
  }

  return 0;
}
