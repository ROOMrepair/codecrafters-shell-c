#ifndef _UTILS_H
#define _UTILS_H

#define BUF_SIZE 1024
#define MAX_ARG_SIZE 64

#ifdef DEBUG
#define deprintf(fmt, ...) printf(fmt, ##__VA_ARGS__)
#define dfor(init, cond, step, body)

#else
#define deprintf(fmt, ...) ((void)0)
#define dfor(init, cond, step, body) \
  do {                               \
  } while (0)
#endif

#define ARRAY_SIZE(x) \
  (sizeof((x)) / sizeof((x)[0]))  // not for pointer or dynamic array

int find_string_in_list(const char** list, int len, const char* str);
int parse_args(const char* str, char* argv[], int max_args);
int parse_args_buildin(const char* str, char* argv[], int max_args);
int parse_echo_like_args(const char* str, char* str_buf, int max_size);

#endif  //! _UTILS_H
