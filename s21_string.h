#ifndef S21_STRING_H
#define S21_STRING_H

#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef unsigned long s21_size_t;
#define S21_NULL ((void *)0)

int s21_sprintf(char *str, const char *format, ...);
void s21_itoa(int num, char *str);
void s21_ftoa(double num, char *str, int precision);
char *s21_strcat(char *dest, const char *src);
char *s21_strcpy(char *dest, const char *src);
size_t s21_strlen(const char *str);
void *s21_memchr(const void *str, int c, s21_size_t n);
int s21_memcmp(const void *str1, const void *str2, s21_size_t n);
void *s21_memcpy(void *dest, const void *src, s21_size_t n);
void *s21_memmove(void *dest, const void *src, s21_size_t n);
void *s21_memset(void *str, int c, s21_size_t n);
char *s21_strncat(char *dest, const char *src, s21_size_t n);
char *s21_strchr(const char *str, int c);
int s21_strncmp(const char *str1, const char *str2, s21_size_t n);
char *s21_strncpy(char *destination, const char *source, s21_size_t n);
const char *s21_strpbrk(const char *str1, const char *str2);
const char *s21_strrchr(const char *str, int c);
const char *s21_strstr(const char *haystack, const char *needle);
char *s21_strtok(char *str, const char *delim);
char *s21_strerror(int errnum);
size_t s21_strcspn(const char *str1, const char *str2);
char *s21_to_upper(const char *str);
char *s21_to_lower(const char *str);
char *s21_insert(const char *src, const char *str, size_t start_index);
char *s21_trim(const char *src, const char *trim_chars);
int s21_sscanf(const char *str, const char *format, ...);
int s21_isspace(char c);
int s21_isdigit_base(char c, int base);
const char *s21_skip_spaces(const char *str);
int s21_parse_int(const char **str, long *result, int base, int width);
int s21_parse_uint(const char **str, unsigned long *result, int base,
                   int width);
int s21_parse_float(const char **str, long double *result, int width);
int s21_parse_string(const char **str, char *result, int width);

#endif