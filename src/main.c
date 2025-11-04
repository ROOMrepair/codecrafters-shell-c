#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "utils.h"

#define ARRAY_SIZE(x) \
  (sizeof((x)) / sizeof((x)[0]))  // not for pointer or dynamic array

const char* delim = " ";
const char* buildin[] = {"type", "echo", "exit"};

int main(int argc, char* argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  char cmd_buf[BUF_SIZE] = {0};

  char* token = NULL;
  char* rest = NULL;

  while (true) {
    printf("$ ");
    if (fgets(cmd_buf, BUF_SIZE, stdin) == NULL) {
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
      if (find_string_in_list(buildin, len, token) >= 0) {  //& type buildin
        printf("%s is a shell builtin\n", token);
      } else {                             //& type search PATH
        const char* env = getenv("PATH");  //! should not modify
        char* env_copy = strdup(env);
        char* env_rest;
        char* dir;
        char path_buf[BUF_SIZE];
        int found = 0;
        int j = 1;
        dir = strtok_r(env_copy, ":", &env_rest);
        while (dir && j > 0 && j < BUF_SIZE) {
          j = snprintf(path_buf, BUF_SIZE, "%s/%s", dir, token);
          // printf("dir: %s  path_buf: %s\n", dir, path_buf);
          if (access(path_buf, X_OK) == 0) {
            printf("%s is %s\n", token, path_buf);
            found = 1;
            break;
          }
          dir = strtok_r(NULL, ":", &env_rest);
        }
        if (found == 0) printf("%s: not found\n", token);

        free(env_copy);
      }
    } else {
      printf("%s: command not found\n", token);
    }
  }

  return 0;
}
