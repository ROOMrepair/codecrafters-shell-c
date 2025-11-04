#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"

#define ARRAY_SIZE(x) \
  (sizeof((x)) / sizeof((x)[0]))  // not for pointer or dynamic array

const char* delim = " ";
const char* buildin[] = {"type", "echo", "exit"};

int main(int argc, char* argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  char cmd_buf[CMD_BUF_SIZE] = {0};
  char word_buf[WORD_BUF_SIZE] = {0};

  char* token = NULL;
  char* rest = NULL;

  while (true) {
    printf("$ ");
    if (fgets(cmd_buf, CMD_BUF_SIZE, stdin) == NULL) {
      printf("error while reading cmd\n");
      return 1;
    }

    cmd_buf[strcspn(cmd_buf, "\n")] = 0;
    token = strtok_r(cmd_buf, delim, &rest);

    if (!token) continue;              // 直接回车
    if (strcmp(token, "exit") == 0) {  //& exit
      token = strtok_r(NULL, delim, &rest);
      if (!token) return 0;

      int exitcode = atoi(token);
      return exitcode;

    } else if (strcmp(token, "echo") == 0) {  //& echo
      printf("%s\n", rest);
    } else if (strcmp(token, "type") == 0) {  //& type
      token = strtok_r(NULL, delim, &rest);
      if (!token) {
        printf("usage: type <cmd>\n");
        continue;
      }
      int len = ARRAY_SIZE(buildin);
      if (find_string_in_list(buildin, len, token) >= 0) {
        printf("%s is a shell builtin\n", token);
      } else {
        printf("%s: not found\n", token);
      }
    } else {
      printf("%s: command not found\n", token);
    }
  }

  return 0;
}
