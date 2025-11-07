#ifndef _UTILS_H
#define _UTILS_H

#define BUF_SIZE 1024
#define MAX_ARG_SIZE 64

#define ARRAY_SIZE(x) (sizeof((x)) / sizeof((x)[0]))

int find_string_in_list(const char** list, int len, const char* str);
int parse_args(const char* str, char* argv[], int max_args);
int analyse_args_(const char* const* argv, int n);

#endif  //! _UTILS_H
