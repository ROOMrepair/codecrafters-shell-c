#include "utils.h"

#include <string.h>

//? 怎么确保 str 一定是标准字符串
bool chop_by_delim(const char* str, char* out, int out_size, char delim) {
  if (!str || !out || strlen(str) <= 0 || out_size <= 0) return false;

  int i = 0;
  while (str[i] != '\n' && str[i] != '\0' && str[i] != delim &&
         i < out_size - 1) {
    out[i] = str[i];
    i += 1;
  }

  if (str[i] == delim || str[i] == '\n' || str[i] == '\0') {
    out[i] = '\0';
    return true;
  }

  //! out = "" 这样直接改变指针指向了
  out[0] = '\0';
  return false;
}
