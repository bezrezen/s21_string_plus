#include "s21_string.h"

int s21_memcmp(const void *str1, const void *str2, s21_size_t n) {
  int result = 0;
  unsigned char *mem1 = (unsigned char *)str1;
  unsigned char *mem2 = (unsigned char *)str2;
  for (s21_size_t i = 0; i < n; i++) {
    if (*mem1 != *mem2) {
      result = *mem1 - *mem2;
      break;
    }
    mem1++;
    mem2++;
  }
  return result;
}