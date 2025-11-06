#include "utils.h"

#include <assert.h>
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

//!! 处理以 \ ' " 结尾
int parse_args_(const char* str, char* argv[], int max_args, char* str_buf,
                int* echo_count) {
  int argc = 0;
  int count = 0;
  int str_count = 0;
  char token_buf[BUF_SIZE] = {0};

  const char* p = str;
  // str_count 用于echo  token_count 用于 argv
  while (argc < max_args - 1 && str_count < BUF_SIZE - 1) {
    if (*p == '\0') {
      assert(count < BUF_SIZE);
      if (count > 0) {
        token_buf[count] = '\0';
        argv[argc++] = strdup(token_buf);
      }
      count = 0;
      break;
    }
    if (*p == ' ') {  //& jump over space not in block
      while (isspace(*p)) p++;
      assert(count < BUF_SIZE);
      if (*p != '\0') {
        str_buf[str_count++] = ' ';  // 如果不是末尾,添加分割
        if (count > 0) {
          token_buf[count] = '\0';
          argv[argc++] = strdup(token_buf);
        }
      }
      count = 0;
    } else if (*p == '\"') {
      char queto = *p++;
      while (*p && *p != queto && count < BUF_SIZE - 1 &&
             str_count < BUF_SIZE - 1) {
        if (*p == '\\') {
          char next = p[1];
          // peek next one and keep escape for now
          if (next == '\0') {
            char c = *p;
            token_buf[count++] = c;
            str_buf[str_count++] = c;
            p++;
            break;
          }
          if (next == '\\' || next == '\"' || next == '$' || next == '`' ||
              next == '\n') {
            p++;  // skip escape
          }
          // p 没有++ ，还是指向escape
        }
        if (*p == '\0') {
          break;
        }
        char c = *p;
        token_buf[count++] = c;
        str_buf[str_count++] = c;
        p++;
      }
      if (*p) p++;  // 跳过末尾的引号
    } else if (*p == '\'') {
      char queto = *p++;
      while (*p && *p != queto && count < BUF_SIZE - 1 &&
             str_count < BUF_SIZE - 1) {
        char c = *p;
        token_buf[count++] = c;
        str_buf[str_count++] = c;
        p++;
      }
      if (*p) p++;               // 跳过末尾的引号
    } else if (*p == '\\') {     //& escape block outside of queto
      p++;                       // escape next word
      if (*p == '\0') continue;  //! 结尾应该怎么办
      if (count < BUF_SIZE - 1 && str_count < BUF_SIZE - 1) {
        char c = *p;
        token_buf[count++] = c;
        str_buf[str_count++] = c;
        p++;
      }
    } else {  //& word
      while (*p && !isspace(*p) && *p != '\'' && *p != '\"' && *p != '\\' &&
             count < BUF_SIZE - 1 && str_count < BUF_SIZE - 1) {
        char c = *p;
        token_buf[count++] = c;
        str_buf[str_count++] = c;
        p++;
      }
    }
  }
  argv[argc] = NULL;
  str_buf[str_count] = '\0';
  *echo_count = str_count;
  return argc;
}
