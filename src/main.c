#include <assert.h>
#include <fcntl.h>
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
typedef enum {
  REDIR_NONE = 0,
  REDIR_STDOUT_TRUNC,   // >
  REDIR_STDERR_TRUNC,   // 2>
  REDIR_STDOUT_APPEND,  // >>
  REDIR_STDERR_APPEND   // 2>>
} RedirType;

int get_redir_type(const char* token) {
  if (strcmp(token, ">") == 0 || strcmp(token, "1>") == 0) return 1;
  if (strcmp(token, "2>") == 0) return 2;
  if (strcmp(token, ">>") == 0 || strcmp(token, "1>>") == 0) return 3;
  if (strcmp(token, "2>>") == 0) return 4;
  return 0;  // 没有匹配
}

int main(int argc, char* argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  const char* const home_path = getenv("HOME");
  const char* const env = getenv("PATH");

  char cmd_buf[BUF_SIZE] = {0};
  char* token = NULL;
  char* token_p = NULL;
  char* cmd_rest = NULL;
  char* redirect_path = NULL;
  bool is_redirect = false;

  while (true) {
    printf("$ ");
    if (fgets(cmd_buf, BUF_SIZE, stdin) == NULL) {
      perror("error while reading cmd\n");
      return 1;
    }

    cmd_buf[strcspn(cmd_buf, "\n")] = 0;
    is_redirect = false;

    int argc = 0;
    int argc_for_redirect = 0;
    char* argv[MAX_ARG_SIZE] = {0};
    char* argv_for_redirect[MAX_ARG_SIZE] = {0};
    RedirType rt = 0;
    argc = parse_args(cmd_buf, argv, MAX_ARG_SIZE);
#ifdef DEBUG
    for (int i = 0; i < argc; ++i) {
      printf("arg:%d=%s\n", i, argv[i]);
    }
#endif
    token = argv[0];
    if (!token) continue;
    // check redirect cmd
    for (int i = 0; i < argc - 1; ++i) {
      token_p = argv[i];
      argv_for_redirect[i] = argv[i];
      if (token_p == NULL) {
        argv_for_redirect[i] = NULL;
        break;
      }
      int type = get_redir_type(token_p);
      if (type > 0) {
        argc_for_redirect = i;
        argv_for_redirect[i] = NULL;
        redirect_path = argv[i + 1];
        is_redirect = true;
        rt = type;
        break;
      }
    }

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
      // build strbuf for echo
      int str_count = 0;
      char str_buf[BUF_SIZE] = {0};
      char** arg_list = NULL;
      int arg_list_n = 0;
      if (is_redirect) {
        arg_list_n = argc_for_redirect;
        arg_list = argv_for_redirect;
      } else {
        arg_list_n = argc;
        arg_list = argv;
      }
      for (int i = 1;
           i < arg_list_n && str_count < BUF_SIZE - 1 && arg_list[i] != NULL;
           i++) {
        const char* p = arg_list[i];
        while (*p && str_count < BUF_SIZE - 1) {
          str_buf[str_count++] = *p;
          p++;
        }
        if (i != arg_list_n - 1 && str_count < BUF_SIZE - 1) {
          str_buf[str_count++] = ' ';
        }
      }
      str_buf[str_count] = '\0';
      if (is_redirect) {
        assert(rt != REDIR_NONE);
        int flags = O_WRONLY | O_CREAT;
        int target_fd;

        switch (rt) {
          case REDIR_STDOUT_TRUNC:
            flags |= O_TRUNC;
            target_fd = STDOUT_FILENO;
            break;
          case REDIR_STDERR_TRUNC:
            flags |= O_TRUNC;
            target_fd = STDERR_FILENO;
            break;
          case REDIR_STDOUT_APPEND:
            flags |= O_APPEND;
            target_fd = STDOUT_FILENO;
            break;
          case REDIR_STDERR_APPEND:
            flags |= O_APPEND;
            target_fd = STDERR_FILENO;
            break;
          default:
            exit(1);
            break;
        }
        int fd = open(redirect_path, flags, 0666);
        if (fd < 0) {
          perror(redirect_path);
          continue;
        }

        if (rt == REDIR_STDERR_TRUNC || rt == REDIR_STDERR_APPEND) {
          printf("%s\n", str_buf);
        } else {
          dprintf(fd, "%s\n", str_buf);  // 写入文件
        }
        close(fd);
      } else {
        printf("%s\n", str_buf);
      }
    } else if (strcmp(token, "type") == 0) {  //& type buiilen
      token = argv[1];
      if (!token) {
        printf("usage: type <cmd>\n");
        continue;
      }
      int len = ARRAY_SIZE(buildin);
      if (find_string_in_list(buildin, len, token) >= 0) {  //& type buildin
        printf("%s is a shell builtin\n", token);
      } else {  //& type search PATH for exec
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
        // child process
        if (is_redirect) {
          assert(rt != REDIR_NONE);
          int flags = O_WRONLY | O_CREAT;
          int target_fd;

          switch (rt) {
            case REDIR_STDOUT_TRUNC:
              flags |= O_TRUNC;
              target_fd = STDOUT_FILENO;
              break;
            case REDIR_STDERR_TRUNC:
              flags |= O_TRUNC;
              target_fd = STDERR_FILENO;
              break;
            case REDIR_STDOUT_APPEND:
              flags |= O_APPEND;
              target_fd = STDOUT_FILENO;
              break;
            case REDIR_STDERR_APPEND:
              flags |= O_APPEND;
              target_fd = STDERR_FILENO;
              break;
            default:
              exit(1);
              break;
          }

          int fd = open(redirect_path, flags, 0666);
          if (fd < 0) {
            perror(redirect_path);
            exit(1);
          }

          dup2(fd, target_fd);  // 重定向 stdout 或 stderr
          close(fd);

          if (execv(path_buf, argv_for_redirect) < 0) {
            perror(argv_for_redirect[0]);
            exit(1);
          }
        } else {
          if (execv(path_buf, argv) < 0) {
            perror(argv[0]);
            exit(1);
          }
        }
      } else {
        // parent process
        int status;
        if (waitpid(pid, &status, 0) < 0) {
          perror("waitpid");
        }
      }
    }

    for (int i = 0; i < argc; ++i) {
      free(argv[i]);
    }
  }

  return 0;
}
