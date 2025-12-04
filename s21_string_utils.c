#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>

#include "s21_string.h"

int s21_isspace(char c) {
  return (c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == '\f' ||
          c == '\v');
}

int s21_isdigit_base(char c, int base) {
  if (base == 10) {
    return isdigit(c);
  } else if (base == 16) {
    return isxdigit(c);
  } else if (base == 8) {
    return (c >= '0' && c <= '7');
  }
  return -1;
}

const char *s21_skip_spaces(const char *str) {
  while (s21_isspace(*str)) str++;
  return str;
}

int s21_parse_int(const char **str, long *result, int base, int width) {
  if (!str || !*str) return 0;
  const char *start = *str;
  *str = s21_skip_spaces(*str);
  if (!**str || width == 0) return 0;

  int sign = 1;
  if (**str == '-') {
    sign = -1;
    (*str)++;
    width--;
  } else if (**str == '+') {
    (*str)++;
    width--;
  }

  if (base == 0 || base == 16) {
    if (width >= 2 && (*str)[0] == '0' && tolower((*str)[1]) == 'x') {
      base = 16;
      *str += 2;
      width -= 2;
    } else if (base == 0 && **str == '0') {
      base = 8;
      (*str)++;
      width--;
    } else if (base == 0) {
      base = 10;
    }
  }

  long value = 0;
  int count = 0;
  while (width > 0 && s21_isdigit_base(**str, base)) {
    int digit;
    if (isdigit(**str))
      digit = **str - '0';
    else
      digit = tolower(**str) - 'a' + 10;
    if (digit >= base) break;
    value = value * base + digit;
    (*str)++;
    width--;
    count++;
  }
  *result = sign * value;
  return count > 0 ? (int)(*str - start) : 0;
}

int s21_parse_uint(const char **str, unsigned long *result, int base,
                   int width) {
  if (!str || !*str) return 0;
  const char *start = *str;
  *str = s21_skip_spaces(*str);
  if (!**str || width == 0) return 0;

  if (base == 0 || base == 16) {
    if (width >= 2 && (*str)[0] == '0' && tolower((*str)[1]) == 'x') {
      base = 16;
      *str += 2;
      width -= 2;
    } else if (base == 0 && **str == '0') {
      base = 8;
      (*str)++;
      width--;
    } else if (base == 0) {
      base = 10;
    }
  }

  unsigned long value = 0;
  int count = 0;
  while (width > 0 && s21_isdigit_base(**str, base)) {
    int digit;
    if (isdigit(**str))
      digit = **str - '0';
    else
      digit = tolower(**str) - 'a' + 10;
    if (digit >= base) break;
    value = value * base + digit;
    (*str)++;
    width--;
    count++;
  }
  *result = value;
  return count > 0 ? (int)(*str - start) : 0;
}

int s21_parse_float(const char **str, long double *result, int width) {
  if (!str || !*str) return 0;
  const char *start = *str;
  *str = s21_skip_spaces(*str);
  if (!**str || width == 0) return 0;

  int sign = 1;
  if (**str == '-') {
    sign = -1;
    (*str)++;
    width--;
  } else if (**str == '+') {
    (*str)++;
    width--;
  }

  if (width >= 3 && tolower((*str)[0]) == 'n' && tolower((*str)[1]) == 'a' &&
      tolower((*str)[2]) == 'n') {
    *str += 3;
    *result = sign * NAN;
    return 3;
  }
  if (width >= 3 && tolower((*str)[0]) == 'i' && tolower((*str)[1]) == 'n' &&
      tolower((*str)[2]) == 'f') {
    *str += 3;
    *result = sign * INFINITY;
    return 3;
  }

  long double value = 0.0;
  int count = 0;
  while (width > 0 && isdigit(**str)) {
    value = value * 10.0 + (**str - '0');
    (*str)++;
    width--;
    count++;
  }
  if (width > 0 && **str == '.') {
    (*str)++;
    width--;
    long double fraction = 0.0;
    long double divisor = 10.0;
    while (width > 0 && isdigit(**str)) {
      fraction += (**str - '0') / divisor;
      divisor *= 10.0;
      (*str)++;
      width--;
      count++;
    }
    value += fraction;
  }
  if (width > 0 && tolower(**str) == 'e') {
    (*str)++;
    width--;
    int exp_sign = 1;
    if (width > 0 && **str == '-') {
      exp_sign = -1;
      (*str)++;
      width--;
    } else if (width > 0 && **str == '+') {
      (*str)++;
      width--;
    }
    int exponent = 0;
    while (width > 0 && isdigit(**str)) {
      exponent = exponent * 10 + (**str - '0');
      (*str)++;
      width--;
      count++;
    }
    value *= powl(10.0L, exp_sign * exponent);
  }
  *result = sign * value;
  return count > 0 ? (int)(*str - start) : 0;
}

int s21_parse_string(const char **str, char *result, int width) {
  if (!str || !*str) return 0;
  const char *start = *str;
  *str = s21_skip_spaces(*str);
  if (!**str || width == 0) return 0;

  int count = 0;
  while (width > 0 && **str && !s21_isspace(**str)) {
    if (result) *result++ = **str;
    (*str)++;
    width--;
    count++;
  }
  if (result) *result = '\0';
  return count > 0 ? (int)(*str - start) : 0;
}
