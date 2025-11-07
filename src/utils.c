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

int analyse_args_(const char* const* argv, int n) { return 0; }

int parse_args(const char* str, char* argv[], int max_args) {
  int argc = 0;
  char token_buf[BUF_SIZE] = {0};
  int count = 0;
  bool is_last_space = false;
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
      assert(count < BUF_SIZE);
      if (*p != '\0') {
        if (count > 0) {
          token_buf[count] = '\0';
          argv[argc++] = strdup(token_buf);
        }
      }
      count = 0;
      is_last_space = true;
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
        }
        if (*p == '\0') {
          break;
        }
        token_buf[count++] = *p++;
      }
      if (*p) p++;  // skip queto
      is_last_space = false;
    } else if (*p == '\'') {
      //! in single queto everything is literal
      char queto = *p++;
      while (*p && *p != queto && count < BUF_SIZE - 1) {
        token_buf[count++] = *p++;
      }
      if (*p) p++;  // skip queto
      is_last_space = false;
    } else if (*p == '\\') {     //& escape block outside of queto
      p++;                       // escape next word
      if (*p == '\0') continue;  //! todo end with escape
      // echo 'sdd s'\ 1>aaa
      // sdd s 1
      if (count < BUF_SIZE - 1) {
        token_buf[count++] = *p++;
      }
      if (*p == '>') {  //& redirect after \ sign
        // first split word
        assert(count > 0);
        token_buf[count] = '\0';
        argv[argc++] = strdup(token_buf);
        count = 0;
        // then split >
        if (argc < max_args - 1) {
          // check double >
          token_buf[count++] = *p;
          if (p[1] == '>') {
            p++;
            token_buf[count++] = *p;
          }
          token_buf[count] = '\0';
          argv[argc++] = strdup(token_buf);
        }
        p++;
        count = 0;
      }
      is_last_space = false;
    } else if (*p == '>') {  //&  redirect sign outside of queto block
                             //? aaa >bbb
                             //? aaa\d>bbb
#ifdef DEBUG
      printf("is_last_space=%d, count=%d\n", is_last_space, count);
#endif
      assert(is_last_space && count == 0);
      token_buf[count++] = *p;
      if (p[1] == '>') {
        p++;
        token_buf[count++] = *p;
      }
      token_buf[count] = '\0';
      argv[argc++] = strdup(token_buf);
      p++;
      count = 0;

      //  skip next split token
      while (isspace(*p)) p++;
      is_last_space = false;

    } else {  //& word
      // peek file decorator
      bool find_file_decorator = false;
      if (is_last_space && (*p == '1' || *p == '2')) {
        assert(count == 0);
        if (p[1] == '>') {
          find_file_decorator = true;
        }
      }

      while (*p && !isspace(*p) && *p != '\'' && *p != '\"' && *p != '\\' &&
             *p != '>' && count < BUF_SIZE - 1) {
        token_buf[count++] = *p++;
      }

      if (find_file_decorator) {
        //? aaa 1>bbb not aaa1>bbb
        //& redirect after space
        assert(*p == '>' && count == 1);
        // split token '1>'
        token_buf[count++] = *p;
        if (p[1] == '>') {
          p++;
          token_buf[count++] = *p;
        }
        token_buf[count] = '\0';
        argv[argc++] = strdup(token_buf);
        p++;
        count = 0;
        //  skip next split token
        while (isspace(*p)) p++;
      } else if (*p == '>') {
        //? aaa>bbb not aaa >bbb,last ch cannot be a space
        //& redirect after a word
        // first split word
        assert(count > 0);
        token_buf[count] = '\0';
        argv[argc++] = strdup(token_buf);
        count = 0;
        // then split >
        if (argc < max_args - 1) {
          token_buf[count++] = *p;
          if (p[1] == '>') {
            p++;
            token_buf[count++] = *p;
          }
          token_buf[count] = '\0';
          argv[argc++] = strdup(token_buf);
        }
        p++;
        count = 0;
      }

      is_last_space = false;
    }
  }
  argv[argc] = NULL;
  return argc;
}
