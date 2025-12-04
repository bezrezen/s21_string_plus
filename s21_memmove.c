#include "s21_string.h"

void *s21_memmove(void *dest, const void *src, s21_size_t n) {
  if (dest == S21_NULL || src == S21_NULL) return S21_NULL;
  unsigned char *to = (unsigned char *)dest;
  unsigned char *from = (unsigned char *)src;
  char *buffer = (unsigned char *)malloc(sizeof(unsigned char) * n);
  if (!buffer) return S21_NULL;
  s21_memcpy(buffer, from, n);
  s21_memcpy(to, buffer, n);
  free(buffer);
  return dest;
}