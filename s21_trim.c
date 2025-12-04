#include <stddef.h>
#include <stdlib.h>

#include "s21_string.h"

char *s21_trim(const char *src, const char *trim_chars) {
  if (!src || !trim_chars) return NULL;
  size_t len = s21_strlen(src);
  if (!len) {
    char *result = (char *)malloc(1);
    result[0] = '\0';
    return result;
  }
  if (!*trim_chars) {
    char *result = (char *)malloc(len + 1);
    s21_strcpy(result, src);
    return result;
  }
  size_t start = 0, end = len;
  int all_trimmed = 1;
  for (size_t i = 0; i < len; i++) {
    int is_trim_char = 0;
    for (size_t j = 0; trim_chars[j]; j++) {
      if (src[i] == trim_chars[j]) {
        is_trim_char = 1;
        break;
      }
    }
    if (!is_trim_char) {
      start = i;
      all_trimmed = 0;
      break;
    }
  }
  if (all_trimmed) {
    char *result = (char *)malloc(1);
    result[0] = '\0';
    return result;
  }
  for (size_t i = len; i > 0; i--) {
    int is_trim_char = 0;
    for (size_t j = 0; trim_chars[j]; j++) {
      if (src[i - 1] == trim_chars[j]) {
        is_trim_char = 1;
        break;
      }
    }
    if (!is_trim_char) {
      end = i;
      break;
    }
  }
  char *result = (char *)malloc(end - start + 1);
  for (size_t i = start; i < end; i++) {
    result[i - start] = src[i];
  }
  result[end - start] = '\0';
  return result;
}