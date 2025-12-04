#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>

#include "s21_string.h"

int s21_sscanf(const char *str, const char *format, ...) {
  if (!str || !format || *str == '\0') return -1;
  va_list args;
  va_start(args, format);
  int count = 0;
  int n_value = 0;

  while (*format) {
    if (*format != '%') {
      if (s21_isspace(*format)) {
        format = s21_skip_spaces(format);
        const char *before = str;
        str = s21_skip_spaces(str);
        n_value += (str - before);
      } else if (*format == *str) {
        format++;
        str++;
        n_value++;
      } else {
        break;
      }
      continue;
    }

    format++;
    int suppress = 0, width = -1;
    char length = '\0', specifier = '\0';

    if (*format == '*') {
      suppress = 1;
      format++;
    }

    while (isdigit(*format)) {
      if (width == -1) width = 0;
      width = width * 10 + (*format - '0');
      format++;
    }
    if (width == -1) width = 0x7FFFFFFF;

    if (*format == 'h' || *format == 'l' || *format == 'L') {
      length = *format++;
    }

    specifier = *format;
    if (*format) format++;

    if (specifier == '%') {
      if (*str == '%') {
        str++;
        n_value++;
        continue;
      } else
        break;
    }

    if (specifier == 'n') {
      if (!suppress) {
        int *n_ptr = va_arg(args, int *);
        *n_ptr = n_value;
      }
      continue;
    }

    str = s21_skip_spaces(str);
    if (!*str && specifier != 'c') break;

    if (specifier == 'c') {
      if (!suppress) {
        char *dest = va_arg(args, char *);
        *dest = *str;
      }
      if (*str) {
        str++;
        n_value++;
      }
      if (!suppress) count++;
    } else if (specifier == 'd' || specifier == 'i') {
      long result;
      int base = (specifier == 'i') ? 0 : 10;
      int consumed = s21_parse_int(&str, &result, base, width);
      if (consumed) {
        if (!suppress) {
          if (length == 'h') {
            short *dest = va_arg(args, short *);
            *dest = (short)result;
          } else if (length == 'l') {
            long *dest = va_arg(args, long *);
            *dest = result;
          } else {
            int *dest = va_arg(args, int *);
            *dest = (int)result;
          }
          count++;
        }
        n_value += consumed;
      } else
        break;
    } else if (specifier == 'u' || specifier == 'x' || specifier == 'X' ||
               specifier == 'o') {
      unsigned long result;
      int base = (specifier == 'x' || specifier == 'X') ? 16
                 : (specifier == 'o')                   ? 8
                                                        : 10;
      int consumed = s21_parse_uint(&str, &result, base, width);
      if (consumed) {
        if (!suppress) {
          if (length == 'h') {
            unsigned short *dest = va_arg(args, unsigned short *);
            *dest = (unsigned short)result;
          } else if (length == 'l') {
            unsigned long *dest = va_arg(args, unsigned long *);
            *dest = result;
          } else {
            unsigned int *dest = va_arg(args, unsigned int *);
            *dest = (unsigned int)result;
          }
          count++;
        }
        n_value += consumed;
      } else
        break;
    } else if (specifier == 'f' || specifier == 'e' || specifier == 'E' ||
               specifier == 'g' || specifier == 'G') {
      long double result;
      int consumed = s21_parse_float(&str, &result, width);
      if (consumed) {
        if (!suppress) {
          if (length == 'L') {
            long double *dest = va_arg(args, long double *);
            *dest = result;
          } else {
            float *dest = va_arg(args, float *);
            *dest = (float)result;
          }
          count++;
        }
        n_value += consumed;
      } else
        break;
    } else if (specifier == 's') {
      char temp[1024] = {0};
      int consumed = s21_parse_string(&str, suppress ? NULL : temp, width);
      if (consumed) {
        if (!suppress) {
          char *dest = va_arg(args, char *);
          s21_strcpy(dest, temp);
          count++;
        }
        n_value += consumed;
      } else
        break;
    } else if (specifier == 'p') {
      unsigned long result;
      int consumed = s21_parse_uint(&str, &result, 16, width);
      if (consumed) {
        if (!suppress) {
          void **dest = va_arg(args, void **);
          *dest = (void *)result;
          count++;
        }
        n_value += consumed;
      } else
        break;
    }
  }

  va_end(args);
  return count;
}