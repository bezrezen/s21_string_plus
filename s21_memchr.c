#include "s21_string.h"

void *s21_memchr(const void *str, int c, s21_size_t n) {
  void *result = S21_NULL;
  unsigned char *mem = (unsigned char *)str;
  for (s21_size_t i = 0; i < n; i++) {
    if (*mem == (unsigned char)c) {
      result = mem;
      break;
    }
    mem++;
  }
  return result;
}