#include "utils.h"

#include <assert.h>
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

//!! end with \ ' "
int parse_args(const char* str, char* argv[], int max_args) {
  int argc = 1;
  char token_buf[BUF_SIZE] = {0};
  int count = 0;
  // similar to echo like args parse
  // but put every token into argv
  const char* p = str;
  while (argc < max_args - 1) {
    //? when to record a token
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
      //? 似乎只能在block 外空格和 \0 处分割一个token
      assert(count < BUF_SIZE);
      if (*p != '\0') {
        if (count > 0) {
          token_buf[count] = '\0';
          argv[argc++] = strdup(token_buf);
        }
      }
      count = 0;
    } else if (*p == '\"') {
      char queto = *p++;
      while (*p && *p != queto && count < BUF_SIZE - 1) {
        if (*p == '\\') {
          char next = p[1];
          // peek next one and keep escape for now
          if (next == '\0') {
            token_buf[count++] = *p++;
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
        token_buf[count++] = *p++;
      }
      if (*p) p++;  // 跳过末尾的引号
    } else if (*p == '\'') {
      //! in single queto everything is literal
      char queto = *p++;
      while (*p && *p != queto && count < BUF_SIZE - 1) {
        token_buf[count++] = *p++;
      }
      if (*p) p++;               // 跳过末尾的引号
    } else if (*p == '\\') {     //& escape block outside of queto
      p++;                       // escape next word
      if (*p == '\0') continue;  //! 结尾应该怎么办
      if (count < BUF_SIZE - 1) token_buf[count++] = *p++;
    } else {  //& word
      while (*p && !isspace(*p) && *p != '\'' && *p != '\"' && *p != '\\' &&
             count < BUF_SIZE - 1) {
        token_buf[count++] = *p++;
      }
    }
  }
  argv[argc] = NULL;
  return argc;
}

int parse_echo_like_args(const char* str, char* str_buf, int max_size) {
  int count = 0;
  const char* p = str;
  while (*p && count < max_size - 1) {
    if (*p == '\0') break;
    if (*p == ' ') {  //& jump over space not in block
      while (isspace(*p)) p++;
      if (*p != '\0') {
        str_buf[count++] = ' ';  // 如果不是末尾,添加分割
      }
    } else if (*p == '\'') {  //& single queto block
      //! in single queto everything is literal
      char queto = *p++;
      while (*p && *p != queto && count < max_size - 1) {
        str_buf[count++] = *p++;
      }
      if (*p) p++;            // 跳过末尾的引号
    } else if (*p == '\"') {  //& double queto block
      char queto = *p++;
      while (*p && *p != queto && count < max_size - 1) {
        if (*p == '\\') {
          char next = p[1];
          // peek next one and keep escape for now
          if (next == '\0') {
            str_buf[count++] = *p++;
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
        str_buf[count++] = *p++;
      }
      if (*p) p++;            // 跳过末尾的引号
    } else if (*p == '\\') {  //& escape block outside of queto
      p++;                    // escape next word
      if (*p == '\0') break;
      if (count < max_size - 1) str_buf[count++] = *p++;
    } else {  //& word
      while (*p && !isspace(*p) && *p != '\'' && *p != '\"' && *p != '\\' &&
             count < max_size - 1) {
        str_buf[count++] = *p++;
      }
    }
  }
  str_buf[count] = '\0';
  return count;
}
