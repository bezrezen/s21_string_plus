#include <stdio.h>

#include "s21_string.h"

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  const char *s1 = str1;
  while (*s1) {
    const char *s2 = str2;
    while (*s2) {
      if (*s1 == *s2) {
        return s1 - str1;
      }
      s2++;
    }
    s1++;
  }
  return s1 - str1;
}