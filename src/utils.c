#include "utils.h"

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
