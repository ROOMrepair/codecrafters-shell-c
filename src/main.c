#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "utils.h"

const char* delim = " ";
const char* buildin[] = {"type", "echo", "exit", "pwd", "cd"};

int main(int argc, char* argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  const char* const home_path = getenv("HOME");
  const char* const env = getenv("PATH");  //! should not modify

  char cmd_buf[BUF_SIZE] = {0};
  char* token = NULL;
  char* cmd_rest = NULL;

  while (true) {
    printf("$ ");
    if (fgets(cmd_buf, BUF_SIZE, stdin) == NULL) {
      perror("error while reading cmd\n");
      return 1;
    }

    cmd_buf[strcspn(cmd_buf, "\n")] = 0;
    ////////////////////// refact
    int argc = 0;
    int str_count = 0;
    char* argv[MAX_ARG_SIZE] = {0};
    char str_buf[BUF_SIZE] = {0};
    argc = parse_args_(cmd_buf, argv, MAX_ARG_SIZE, str_buf, &str_count);
    token = argv[0];
    if (!token) continue;
    if (strcmp(token, "exit") == 0) {
      token = argv[1];

      int exitcode = 0;
      if (token) {
        exitcode = atoi(token);
      }

      for (int i = 0; i < argc; ++i) {
        free(argv[i]);
      }
      return exitcode;
    } else if (strcmp(token, "echo") == 0) {  //& echo buildin
      if (strncmp(str_buf, "echo ", 5) == 0) {
        const char* p = str_buf + 5;
        printf("%s\n", p);
      }
      // printf("%s\n", str_buf);
    } else if (strcmp(token, "type") == 0) {  //& type buiilen
      token = argv[1];
      if (!token) {
        printf("usage: type <cmd>\n");
        continue;
      }
      int len = ARRAY_SIZE(buildin);
      if (find_string_in_list(buildin, len, token) >= 0) {  //& type buildin
        printf("%s is a shell builtin\n", token);
      } else {  // # type search PATH for exec
        char* env_copy = strdup(env);
        char* env_rest;
        char* dir;
        char path_buf[BUF_SIZE];
        int found = 0;
        int j = 1;
        dir = strtok_r(env_copy, ":", &env_rest);
        while (dir && j > 0 && j < BUF_SIZE) {
          j = snprintf(path_buf, BUF_SIZE, "%s/%s", dir, token);
          if (access(path_buf, X_OK) == 0) {
            printf("%s is %s\n", token, path_buf);
            found = 1;
            break;
          }
          dir = strtok_r(NULL, ":", &env_rest);
        }
        if (found == 0) fprintf(stderr, "%s: not found\n", token);

        free(env_copy);
      }
    } else if (strcmp(token, "pwd") == 0) {
      char path_buf[BUF_SIZE];
      if (getcwd(path_buf, BUF_SIZE) != NULL) {
        printf("%s\n", path_buf);
      } else {
        fprintf(stderr, "getcwd error\n");
      }
    } else if (strcmp(token, "cd") == 0) {
      token = argv[1];  // only first token is valid
      if (strcmp(token, "~") == 0) {
        if (chdir(home_path) != 0) {
          fprintf(stderr, "cd: %s: No such file or directory\n", home_path);
        }
        continue;
      }
      if (chdir(token) != 0) {
        fprintf(stderr, "cd: %s: No such file or directory\n", token);
      }
    } else {  //& find exectuable search from PATH
      //& run executable
      char* env_copy = strdup(env);
      char* env_rest;
      char* dir;
      char path_buf[BUF_SIZE];
      int found = 0;
      dir = strtok_r(env_copy, ":", &env_rest);
      while (dir) {
        snprintf(path_buf, BUF_SIZE, "%s/%s", dir, token);
        if (access(path_buf, X_OK) == 0) {
          found = 1;
          break;
        }
        dir = strtok_r(NULL, ":", &env_rest);
      }
      free(env_copy);
      if (found == 0) {
        fprintf(stderr, "%s: command not found\n", token);
        continue;
      }

      pid_t pid = fork();
      if (pid < 0) {
        fprintf(stderr, "failed to run %s\n", argv[0]);
        continue;
      }
      if (pid == 0) {
        if (execv(path_buf, argv) < 0) {
          perror(argv[0]);
          exit(1);
        }
      } else {
        int status;
        if (waitpid(pid, &status, 0) < 0) {
          perror("waitpid");
        }
      }
    }

    for (int i = 0; i < argc; ++i) {
      free(argv[i]);
    }
    /////////////// refact end

    ////////////////////// put it here
    /////////////////////////////////
  }

  return 0;
}
