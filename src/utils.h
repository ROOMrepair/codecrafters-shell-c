#ifndef _UTILS_H
#define _UTILS_H

#include <stdbool.h>
#include <stddef.h>

#define BUF_SIZE 1024

int find_string_in_list(const char** list, int len, const char* str);

#endif  //! _UTILS_H
