#include "s21_string.h"

const char *s21_strrchr(const char *str, int c) {
  const char *result = S21_NULL;
  for (s21_size_t i = 0;; i++) {
    if (str[i] == (char)c) {
      result = str + i;
    }
    if (str[i] == '\0') {
      break;
    }
  }
  return result;
}