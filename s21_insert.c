#include <stddef.h>
#include <stdlib.h>

#include "s21_string.h"

char *s21_insert(const char *src, const char *str, size_t start_index) {
  if (!src || !str || start_index > s21_strlen(src)) return NULL;
  size_t src_len = s21_strlen(src);
  size_t str_len = s21_strlen(str);
  char *result = (char *)malloc(src_len + str_len + 1);
  for (size_t i = 0; i < start_index; i++) {
    result[i] = src[i];
  }
  for (size_t i = 0; i < str_len; i++) {
    result[start_index + i] = str[i];
  }
  for (size_t i = start_index; i < src_len; i++) {
    result[i + str_len] = src[i];
  }
  result[src_len + str_len] = '\0';
  return result;
}