#include "utils.h"

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

int find_string_in_list(const char** list, int len, const char* str) {
  int pos = 0;
  for (; pos < len; ++pos) {
    if (strcmp(list[pos], str) == 0) {
      return pos;
    }
  }
  return -1;
}

int parse_args(const char* str, char* argv[], int max_args) {
  int argc = 1;
  const char* p = str;
  while (*p) {
    while (isspace(*p)) p++;
    if (*p == '\0') break;
    if (*p == '\'' || *p == '\"') {
      bool escape_next = false;
      char queto = *p++;

      // $ git commit -m "run" program 1"
      const char* start = p;
      size_t len = 0;
      while (*p != '\0') {
        if (*p == '\\' && !escape_next) {
          escape_next = true;
          p++;
          continue;
        }
        if (escape_next) {
          escape_next = false;
          p++;
          continue;
        }
        if (*p == queto) {
          len = p - start;
          p++;  // 跳过引号
          break;
        }
        p++;
      }
      argv[argc] = strndup(start, len);
      argc++;
    } else {
      const char* start = p;  // word
      while (*p && !isspace(*p)) p++;
      size_t l = p - start;
      argv[argc] = strndup(start, l);
      argc++;
    }
    if (argc >= max_args - 1) break;
  }
  argv[argc] = NULL;
  return argc;
}

int parse_args_buildin(const char* str, char* argv[], int max_args) {
  int argc = 0;
  const char* p = str;
  while (*p) {
    while (isspace(*p)) p++;
    if (*p == '\0') break;
    if (*p == '\'' || *p == '\"') {
      char queto = *p;
      const char* start = p;
      size_t len = 0;
      p++;
      while (*p != '\0') {
        if (*p == queto) {
          len = p - start + 1;
          p++;  // 此处跳过末尾的引号,从下一个开始
          break;
        }
        p++;
      }
      argv[argc] = strndup(start, len);
      argc++;
    } else {
      const char* start = p;  // word
      while (*p && !isspace(*p) && (*p != '\'' && *p != '\"')) p++;
      size_t l = p - start;  // 此处不需要跳过
      argv[argc] = strndup(start, l);
      argc++;
    }

    if (argc >= max_args - 1) break;
  }

  argv[argc] = NULL;
  return argc;
}

// echo 'helo' sd
// helo sd

// echo 'helo'sd
// helosd

// echo 'hello' 'ed'
// hello ed
int parse_echo_like_args(const char* str, char* str_buf, int max_size) {
  int count = 0;
  const char* p = str;
  while (*p && count < max_size - 1) {
    if (*p == '\0') break;
    if (*p == ' ') {  // jump over space not in block
      while (isspace(*p)) p++;
#ifdef DEBUG
      printf("space *p now:%c, count:%d\n", *p, count);
#endif
      if (*p != '\0') {
        str_buf[count++] = ' ';  // 如果不是末尾
      }
    } else if (*p == '\'' || *p == '\"') {  // single & double queto block
      char queto = *p++;
      while (*p && *p != queto) {
#ifdef DEBUG
        printf("queto *p now:%c, count:%d\n", *p, count);
#endif /* ifdef  */
        str_buf[count++] = *p++;
      }
      p++;                    // 跳过末尾的引号
    } else if (*p == '\\') {  // escape block
      p++;
      if (*p == '\0') break;
      if (*p == 'n') {
        continue;  // new line
      }
#ifdef DEBUG
      printf("escape *p now:%c, count:%d\n", *p, count);
#endif
      str_buf[count++] = *p++;
    } else {
      while (*p && !isspace(*p) && *p != '\'' && *p != '\"' && *p != '\\') {
#ifdef DEBUG
        printf("word *p now:%c, count:%d\n", *p, count);
#endif
        str_buf[count++] = *p++;
      }
    }
  }
  str_buf[count] = '\0';
  return count;
}
