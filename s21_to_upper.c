#include <stddef.h>
#include <stdlib.h>

#include "s21_string.h"

char *s21_to_upper(const char *str) {
  if (!str) return NULL;
  size_t len = s21_strlen(str);
  char *result = (char *)malloc(len + 1);
  for (size_t i = 0; i < len; i++) {
    if (str[i] >= 'a' && str[i] <= 'z') {
      result[i] = str[i] - 32;
    } else {
      result[i] = str[i];
    }
  }
  result[len] = '\0';
  return result;
}