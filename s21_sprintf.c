#include <math.h>
#include <stdarg.h>

#include "s21_string.h"

typedef struct {
  int minus;
  int plus;
  int space;
  int zero;
  int width;
  int precision;
  char specifier;
} Format;

void s21_itoa(int num, char *str);
void s21_ftoa(double num, char *str, int precision);

int s21_sprintf(char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);
  char *str_ptr = str;

  while (*format) {
    if (*format != '%') {
      *str_ptr++ = *format++;
      continue;
    }
    format++;

    Format fmt = {0};
    fmt.precision = -1;

    while (*format == '-' || *format == '+' || *format == ' ' ||
           *format == '0') {
      if (*format == '-') fmt.minus = 1;
      if (*format == '+') fmt.plus = 1;
      if (*format == ' ') fmt.space = 1;
      if (*format == '0') fmt.zero = 1;
      format++;
    }

    if (*format >= '0' && *format <= '9') {
      fmt.width = 0;
      while (*format >= '0' && *format <= '9') {
        fmt.width = fmt.width * 10 + (*format - '0');
        format++;
      }
    }

    if (*format == '.') {
      format++;
      fmt.precision = 0;
      while (*format >= '0' && *format <= '9') {
        fmt.precision = fmt.precision * 10 + (*format - '0');
        format++;
      }
    }

    fmt.specifier = *format++;
    char temp[256] = {0};
    char *temp_ptr = temp;

    if (fmt.specifier == 'c') {
      char c = (char)va_arg(args, int);
      *temp_ptr++ = c;
    } else if (fmt.specifier == 'd') {
      int num = va_arg(args, int);
      char num_str[32] = {0};
      s21_itoa(num, num_str);
      if (num >= 0 && fmt.plus)
        *temp_ptr++ = '+';
      else if (num >= 0 && fmt.space)
        *temp_ptr++ = ' ';
      s21_strcat(temp_ptr, num_str);
      temp_ptr += s21_strlen(num_str);
    } else if (fmt.specifier == 'f') {
      double num = va_arg(args, double);
      char num_str[64] = {0};
      s21_ftoa(num, num_str, fmt.precision >= 0 ? fmt.precision : 6);
      if (num >= 0 && fmt.plus)
        *temp_ptr++ = '+';
      else if (num >= 0 && fmt.space)
        *temp_ptr++ = ' ';
      s21_strcat(temp_ptr, num_str);
      temp_ptr += s21_strlen(num_str);
    } else if (fmt.specifier == 's') {
      char *s = va_arg(args, char *);
      if (!s) s = "(null)";
      s21_strcat(temp_ptr, s);
      temp_ptr += s21_strlen(s);
    } else if (fmt.specifier == '%') {
      *temp_ptr++ = '%';
    }

    int len = s21_strlen(temp);
    if (fmt.width > len) {
      int padding = fmt.width - len;
      char pad_char = fmt.zero && !fmt.minus ? '0' : ' ';
      char padded[256] = {0};
      if (fmt.minus) {
        s21_strcat(padded, temp);
        for (int i = 0; i < padding; i++) padded[len + i] = ' ';
      } else {
        for (int i = 0; i < padding; i++) padded[i] = pad_char;
        s21_strcat(padded + padding, temp);
      }
      s21_strcpy(temp, padded);
      temp_ptr = temp + s21_strlen(padded);
    }

    s21_strcpy(str_ptr, temp);
    str_ptr += s21_strlen(temp);
  }

  *str_ptr = '\0';
  va_end(args);
  return str_ptr - str;
}

void s21_itoa(int num, char *str) {
  if (num == 0) {
    *str++ = '0';
    *str = '\0';
    return;
  }
  int is_negative = num < 0;
  if (is_negative) num = -num;
  char temp[32] = {0};
  int i = 0;
  while (num > 0) {
    temp[i++] = (num % 10) + '0';
    num /= 10;
  }
  if (is_negative) temp[i++] = '-';
  int len = i;
  for (i = 0; i < len; i++) str[i] = temp[len - 1 - i];
  str[len] = '\0';
}

void s21_ftoa(double num, char *str, int precision) {
  if (isnan(num) || isinf(num)) {
    s21_strcpy(str, isnan(num) ? "nan" : (num < 0 ? "-inf" : "inf"));
    return;
  }
  int is_negative = num < 0;
  if (is_negative) num = -num;
  double rounding = 0.5;
  for (int i = 0; i < precision; i++) rounding /= 10.0;
  num += rounding;
  long long integer_part = (long long)num;
  double fractional_part = num - integer_part;
  char temp[64] = {0};
  int i = 0;
  s21_itoa(integer_part, temp);
  i = s21_strlen(temp);
  if (precision > 0) {
    temp[i++] = '.';
    for (int j = 0; j < precision; j++) {
      fractional_part *= 10;
      int digit = (int)fractional_part;
      temp[i++] = digit + '0';
      fractional_part -= digit;
    }
  }
  s21_strcpy(str, is_negative ? "-" : "");
  s21_strcat(str, temp);
}