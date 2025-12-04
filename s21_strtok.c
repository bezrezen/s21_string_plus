#include "s21_string.h"

char *s21_strtok(char *str, const char *delim) {
  static char *next = S21_NULL;
  if (str == S21_NULL && next == S21_NULL) return S21_NULL;
  if (delim == S21_NULL) return S21_NULL;
  char *result = S21_NULL;
  if (str != S21_NULL) {
    next = str;
  }
  while (*next != '\0') {
    int is_delim = 0;
    for (s21_size_t i = 0; delim[i] != '\0'; i++) {
      if (*next == delim[i]) {
        is_delim = 1;
        break;
      }
    }
    if (!is_delim) {
      break;
    }
    next++;
  }
  if (*next == '\0') {
    next = S21_NULL;
    return S21_NULL;
  }
  result = next;
  while (*next != '\0') {
    int is_delim = 0;
    for (s21_size_t i = 0; delim[i] != '\0'; i++) {
      if (*next == delim[i]) {
        is_delim = 1;
        break;
      }
    }
    if (is_delim) {
      *next = '\0';
      next++;
      break;
    }
    next++;
  }
  return result;
}