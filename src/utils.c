#include "utils.h"

#include <ctype.h>
#include <stdbool.h>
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
      bool escape_next = false;
      char queto = *p;

      // $ git commit -m "run program 1"
      const char* start = p;
      size_t len = 0;
      p++;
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
        // $ git commit -m "run program 1"
        if (*p == queto) {
          len = p - start + 1;
          p++;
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
