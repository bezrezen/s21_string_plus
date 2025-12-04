#include "s21_string.h"

const char *s21_strpbrk(const char *str1, const char *str2) {
  const char *result = S21_NULL;
  for (s21_size_t i = 0; str1[i] != '\0' && result == S21_NULL; i++) {
    for (s21_size_t j = 0; str2[j] != '\0'; j++) {
      if (str1[i] == str2[j]) {
        result = str1 + i;
        break;
      }
    }
  }
  return result;
}