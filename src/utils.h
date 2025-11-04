#ifndef _UTILS_H
#define _UTILS_H

#include <stdbool.h>
#include <stddef.h>

#define CMD_BUF_SIZE 512
#define WORD_BUF_SIZE 64
#define ARGS_BASE_NUM 32

const char* chop_left_by_delim_(const char* str, char** out, char delim);
const char* chop_left_by_delim(const char* str, char* out, int out_size,
                               char delim);
char** split_by_delim(const char* str, char delim, int* count);

#endif  //! _UTILS_H
