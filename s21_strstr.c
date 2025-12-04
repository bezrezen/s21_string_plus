#include "s21_string.h"

const char *s21_strstr(const char *haystack, const char *needle) {
  if (needle[0] == '\0') return haystack;
  const char *result = S21_NULL;
  for (s21_size_t i = 0; haystack[i] != '\0' && result == S21_NULL; i++) {
    s21_size_t j = 0;
    while (haystack[i + j] == needle[j] && needle[j] != '\0') {
      j++;
    }
    if (needle[j] == '\0') {
      result = haystack + i;
    }
  }
  return result;
}