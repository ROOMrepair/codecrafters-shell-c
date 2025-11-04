#ifndef _UTILS_H
#define _UTILS_H

#include <stdbool.h>
#include <stddef.h>

#define CMD_BUF_SIZE 512
#define WORD_BUF_SIZE 64
#define ARGS_BASE_NUM 32

int find_string_in_list(const char** list, int len, const char* str);

#endif  //! _UTILS_H
