#include "utils.h"

#include <ctype.h>
#include <stddef.h>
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
      char queto = *p++;
      // "dff"
      const char* start = p;
      while (*p && *p != queto) p++;  // 未处理右侧不闭合/转义
      size_t l = p - start;
      argv[argc] = strndup(start, l);
      argc++;
    } else {
      const char* start = p;  // word
      while (*p && !isspace(*p)) p++;
      size_t len = p - start;
      argv[argc] = strndup(start, len);
      argc++;
    }
    if (argc >= max_args - 1) break;
  }
  argv[argc] = NULL;
  return argc;
}
