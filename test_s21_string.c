#include <check.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "s21_string.h"

START_TEST(s21_strsuspence) {
  char src[] = "";
  char res[] = "";
  ck_assert_int_eq(s21_strcspn(res, src), strcspn(res, src));

  char src1[] = "goga";
  char res1[] = "";
  ck_assert_int_eq(s21_strcspn(res1, src1), strcspn(res1, src1));

  char src2[] =
      "33333333333333333333333333333333333333333333333333333333333333"
      "333333333333333333333333";
  char res2[] =
      "11111111111111111111111111111111111111111111111111111111111111"
      "111111111111111111111113";
  ck_assert_int_eq(s21_strcspn(res2, src2), strcspn(res2, src2));
}
END_TEST

START_TEST(test_s21_strerror) {
  ck_assert_str_eq(s21_strerror(1), strerror(1));
  ck_assert_str_eq(s21_strerror(-1), strerror(-1));
  ck_assert_str_eq(s21_strerror(1000), strerror(1000));
}
END_TEST

START_TEST(test_s21_memchr_normal) {
  char str[] = "vova was here";
  int c = 'o';
  size_t n = strlen(str);
  ck_assert_ptr_eq(s21_memchr(str, c, n), memchr(str, c, n));
  ck_assert_ptr_eq(s21_memchr(str, 'e', n), memchr(str, 'e', n));
  ck_assert_ptr_eq(s21_memchr(str, 'a', n), memchr(str, 'a', n));
  ck_assert_ptr_eq(s21_memchr(str, '\0', n), memchr(str, '\0', n));
}
END_TEST

START_TEST(test_s21_memchr_edge_cases) {
  char str[] = "";
  size_t n = strlen(str);
  ck_assert_ptr_eq(s21_memchr(str, 'a', n), memchr(str, 'a', n));
  ck_assert_ptr_eq(s21_memchr(str, '\0', n), memchr(str, '\0', n));
}
END_TEST

START_TEST(test_s21_memcmp_normal) {
  char str1[] = "hello";
  char str2[] = "hello";
  char str3[] = "hellp";
  ck_assert_int_eq(s21_memcmp(str1, str2, 5), memcmp(str1, str2, 5));
  ck_assert_int_eq(s21_memcmp(str1, str3, 5), memcmp(str1, str3, 5));
}
END_TEST

START_TEST(test_s21_memcmp_partial_compare) {
  char str1[] = "hello world";
  char str2[] = "hellp world";
  ck_assert_int_eq(s21_memcmp(str1, str2, 4), memcmp(str1, str2, 4));
  ck_assert_int_eq(s21_memcmp(str1, str2, 5), memcmp(str1, str2, 5));
}
END_TEST

START_TEST(test_s21_memcpy_normal) {
  char src[] = "hello";
  char dest1[10] = {0};
  char dest2[10] = {0};
  s21_memcpy(dest1, src, 5);
  memcpy(dest2, src, 5);
  ck_assert_mem_eq(dest1, dest2, 5);
}
END_TEST

START_TEST(test_s21_memcpy_edge_cases) {
  char src[] = "";
  char dest1[10] = {0};
  char dest2[10] = {0};
  void *result = s21_memcpy(dest1, src, 0);
  memcpy(dest2, src, 0);
  ck_assert_ptr_eq(result, dest1);
  ck_assert_mem_eq(dest1, dest2, 10);
  ck_assert_ptr_eq(s21_memcpy(S21_NULL, src, 0), S21_NULL);
  ck_assert_ptr_eq(s21_memcpy(dest1, S21_NULL, 0), S21_NULL);
}
END_TEST

START_TEST(test_s21_memset_empty) {
  char res[] = "";
  char expected[] = "";
  char replace = '\0';
  s21_size_t n_byte = 0;
  s21_memset(res, replace, n_byte);
  memset(expected, replace, n_byte);
  ck_assert_str_eq(res, expected);
}
END_TEST

START_TEST(test_s21_memset_normal) {
  char str1[10] = {0};
  char str2[10] = {0};
  void *res1 = s21_memset(str1, 'A', 5);
  void *res2 = memset(str2, 'A', 5);
  ck_assert_ptr_eq(res1, str1);
  ck_assert_ptr_eq(res2, str2);
  ck_assert_mem_eq(str1, str2, 5);
}
END_TEST

START_TEST(test_s21_memset_edge_cases) {
  char str1[10] = {0};
  char str2[10] = {0};
  ck_assert_ptr_eq(s21_memset(str1, 'B', 0), str1);
  ck_assert_mem_eq(str2, "\0\0\0\0\0\0\0\0\0\0", 10);
  ck_assert_mem_eq(str1, str2, 10);
  ck_assert_ptr_eq(s21_memset(S21_NULL, 'A', 5), S21_NULL);
}
END_TEST

START_TEST(test_s21_strncat_empty) {
  char src[] = "";
  char res[] = "";
  char expected[] = "";
  s21_size_t n_byte = 0;
  s21_strncat(res, src, n_byte);
  strncat(expected, src, n_byte);
  ck_assert_mem_eq(res, expected, n_byte);
}
END_TEST

START_TEST(test_s21_strncat_string) {
  char buf_s21[128] = {0};
  char buf_libc[128] = {0};
  strcpy(buf_s21, "kot");
  strcpy(buf_libc, "kot");
  s21_strncat(buf_s21, "loshad", 10);
  strncat(buf_libc, "loshad", 10);
  ck_assert_str_eq(buf_s21, buf_libc);

  strcpy(buf_s21, "kot");
  strcpy(buf_libc, "kot");
  s21_strncat(buf_s21, "loshad", 3);
  strncat(buf_libc, "loshad", 3);
  ck_assert_str_eq(buf_s21, buf_libc);

  strcpy(buf_s21, "kot");
  strcpy(buf_libc, "kot");
  s21_strncat(buf_s21, "loshad", 0);
  strncat(buf_libc, "loshad", 0);
  ck_assert_str_eq(buf_s21, buf_libc);

  strcpy(buf_s21, "kot");
  strcpy(buf_libc, "kot");
  s21_strncat(buf_s21, "", 100);
  strncat(buf_libc, "", 100);
  ck_assert_str_eq(buf_s21, buf_libc);

  buf_s21[0] = '\0';
  buf_libc[0] = '\0';
  s21_strncat(buf_s21, "abc", 2);
  strncat(buf_libc, "abc", 2);
  ck_assert_str_eq(buf_s21, buf_libc);

  strcpy(buf_s21, "123");
  strcpy(buf_libc, "123");
  s21_strncat(buf_s21, "456", 10);
  strncat(buf_libc, "456", 10);
  ck_assert_str_eq(buf_s21, buf_libc);
}
END_TEST

START_TEST(test_s21_strchr_abra) {
  const char *s = "Abracadabra";
  const char *empty = "";
  for (char c = 0; c < 127; c++) {
    ck_assert_ptr_eq(strchr(s, c), s21_strchr(s, c));
    ck_assert_ptr_eq(strchr(empty, c), s21_strchr(empty, c));
  }
}
END_TEST

START_TEST(strncmp_1) {
  char str1[50] = "123456789qwertyyuioooo";
  char str2[50] = "123456789qwertyyuioooo";
  s21_size_t bytes = 10;
  ck_assert_int_eq(s21_strncmp(str1, str2, bytes), strncmp(str1, str2, bytes));
}
END_TEST

START_TEST(strncmp_2_str1_is_bigger) {
  char str1[50] = "123456789qwertyyuioooo33333333";
  char str2[50] = "123456789qwertyyuioooo";
  s21_size_t bytes = 25;
  ck_assert_int_eq(s21_strncmp(str1, str2, bytes), strncmp(str1, str2, bytes));
}
END_TEST

START_TEST(strncmp_3_str2_is_bigger) {
  char str1[50] = "123456789qwertyyuioooo";
  char str2[50] = "123456789qwertyyuioooodsadasdasdasd";
  s21_size_t bytes = 25;
  ck_assert_int_eq(s21_strncmp(str1, str2, bytes), strncmp(str1, str2, bytes));
}
END_TEST

START_TEST(strncmp_4_str1_is_emty) {
  char str1[50] = "             ";
  char str2[50] = "123456789qwertyyuioooodsadasdasdasd";
  s21_size_t bytes = 10;
  ck_assert_int_eq(s21_strncmp(str1, str2, bytes), strncmp(str1, str2, bytes));
}
END_TEST

START_TEST(strncmp_5_str2_is_emty) {
  char str1[50] = "123456789qwertyyuioooodsadasdasdasd";
  char str2[50] = "                ";
  s21_size_t bytes = 10;
  ck_assert_int_eq(s21_strncmp(str1, str2, bytes), strncmp(str1, str2, bytes));
}
END_TEST

START_TEST(strncmp_6_str1_spec_char) {
  char str1[50] = "1234567\0 89qwertyyuioooodsadasdasdasd";
  char str2[50] = "1234567asdfasdfasdfsdf  ";
  s21_size_t bytes = 10;
  ck_assert_int_eq(s21_strncmp(str1, str2, bytes), strncmp(str1, str2, bytes));
}
END_TEST

START_TEST(strncmp_7_str1_eq_short) {
  char str1[50] = "1234567\0 89qwertyyuioooodsadasdasdasd";
  char str2[50] = "1234567\0 89qwertyyuioooodsadasdasdasd";
  s21_size_t bytes = 8;
  ck_assert_int_eq(s21_strncmp(str1, str2, bytes), strncmp(str1, str2, bytes));
}
END_TEST

START_TEST(test_s21_strncmp_empty) {
  char str1[] = "";
  char str2[] = "";
  s21_size_t n_byte = 0;
  int got = s21_strncmp(str1, str2, n_byte);
  int expected = strncmp(str1, str2, n_byte);
  if (got > 1) got = 1;
  if (expected > 1) expected = 1;
  if (got < -1) got = -1;
  if (expected < -1) expected = -1;
  ck_assert_int_eq(got, expected);
}
END_TEST

START_TEST(test_s21_strncmp_byte) {
  char str1[] = "floppa";
  char str2[] = "floppa";
  s21_size_t n_byte = 1;
  int got = s21_strncmp(str1, str2, n_byte);
  int expected = strncmp(str1, str2, n_byte);
  if (got > 1) got = 1;
  if (expected > 1) expected = 1;
  if (got < -1) got = -1;
  if (expected < -1) expected = -1;
  ck_assert_int_eq(got, expected);
}
END_TEST

START_TEST(test_s21_strncmp_ahoy) {
  char str1[] = "";
  char str2[] = "ahoy";
  s21_size_t n_byte = 2;
  int got = s21_strncmp(str1, str2, n_byte);
  int expected = strncmp(str1, str2, n_byte);
  if (got > 1) got = 1;
  if (expected > 1) expected = 1;
  if (got < -1) got = -1;
  if (expected < -1) expected = -1;
  ck_assert_int_eq(got, expected);
}
END_TEST

START_TEST(test_s21_strncmp_ahoy2) {
  char str1[] = "ahoy";
  char str2[] = "";
  s21_size_t n_byte = 2;
  int got = s21_strncmp(str1, str2, n_byte);
  int expected = strncmp(str1, str2, n_byte);
  if (got > 1) got = 1;
  if (expected > 1) expected = 1;
  if (got < -1) got = -1;
  if (expected < -1) expected = -1;
  ck_assert_int_eq(got, expected);
}
END_TEST

START_TEST(test_s21_strncmp_null_or_zero) {
  ck_assert_int_eq(s21_strncmp(S21_NULL, "abc", 5), 0);
  ck_assert_int_eq(s21_strncmp("abc", S21_NULL, 5), 0);
  ck_assert_int_eq(s21_strncmp("abc", "xyz", 0), 0);
  ck_assert_int_eq(strncmp("abc", "xyz", 0), 0);
}
END_TEST

START_TEST(test_s21_strncpy_empty) {
  char src[] = "";
  char res[] = "";
  char exp[] = "";
  s21_size_t n_byte = 0;
  s21_strncpy(res, src, n_byte);
  strncpy(exp, src, n_byte);
  ck_assert_str_eq(res, exp);
}
END_TEST

START_TEST(test_s21_strncpy_empty_src) {
  char src[] = "";
  char res[] = "123";
  char exp[] = "123";
  s21_size_t n_byte = 0;
  s21_strncpy(res, src, n_byte);
  strncpy(exp, src, n_byte);
  ck_assert_str_eq(res, exp);
}
END_TEST

START_TEST(test_s21_strncpy_string) {
  char src[] = "123";
  char res[7] = "123";
  char exp[7] = "123";
  s21_size_t n_byte = 2;
  s21_strncpy(res, src, n_byte);
  strncpy(exp, src, n_byte);
  ck_assert_str_eq(res, exp);
}
END_TEST

START_TEST(test_s21_strncpy_n_zero) {
  char src[] = "abc";
  char res[10] = "XXXXXXXX";
  char exp[10] = "XXXXXXXX";
  s21_strncpy(res, src, 10);
  strncpy(exp, src, 10);
  ck_assert_mem_eq(res, exp, 10);
}
END_TEST

START_TEST(test_s21_strlen_normal) {
  ck_assert_int_eq(s21_strlen("hello"), strlen("hello"));
  ck_assert_int_eq(s21_strlen(""), strlen(""));
}
END_TEST

START_TEST(test_s21_strlen_long_string) {
  char long_str[1001];
  for (int i = 0; i < 1000; i++) long_str[i] = 'a';
  long_str[1000] = '\0';
  ck_assert_int_eq(s21_strlen(long_str), strlen(long_str));
}
END_TEST

START_TEST(test_s21_strpbrk_normal) {
  ck_assert_ptr_eq(s21_strpbrk("hello world", "ow"),
                   strpbrk("hello world", "ow"));
  ck_assert_ptr_eq(s21_strpbrk("hello", "xyz"), strpbrk("hello", "xyz"));
}
END_TEST

START_TEST(test_s21_strpbrk_empty_null) {
  ck_assert_ptr_eq(s21_strpbrk("", "abc"), strpbrk("", "abc"));
  ck_assert_ptr_eq(s21_strpbrk("hello", ""), strpbrk("hello", ""));
}
END_TEST

START_TEST(test_s21_strpbrk_repeated_chars) {
  ck_assert_ptr_eq(s21_strpbrk("hello world", "ooo"),
                   strpbrk("hello world", "ooo"));
}
END_TEST

START_TEST(test_s21_strrchr_normal) {
  ck_assert_ptr_eq(s21_strrchr("hello world", 'l'),
                   strrchr("hello world", 'l'));
  ck_assert_ptr_eq(s21_strrchr("hello", 'x'), strrchr("hello", 'x'));
  ck_assert_ptr_eq(s21_strrchr("hello", '\0'), strrchr("hello", '\0'));
}
END_TEST

START_TEST(test_s21_strrchr_empty) {
  char src[] = "";
  char find = '3';
  ck_assert_ptr_eq(s21_strchr(src, find), strchr(src, find));
}
END_TEST

START_TEST(test_s21_strrchr_abobasnutAs) {
  char src[] = "abobasnutAs";
  char find = '3';
  ck_assert_ptr_eq(s21_strchr(src, find), strchr(src, find));
}
END_TEST

START_TEST(test_s21_strstr_normal) {
  ck_assert_ptr_eq(s21_strstr("hello world", "world"),
                   strstr("hello world", "world"));
  ck_assert_ptr_eq(s21_strstr("hello", ""), strstr("hello", ""));
  ck_assert_ptr_eq(s21_strstr("hello", "xyz"), strstr("hello", "xyz"));
}
END_TEST

START_TEST(test_s21_strtok_normal) {
  char str1[] = ",hello, world;test,";
  char str2[] = ",hello, world;test,";
  char *token1 = s21_strtok(str1, ",;");
  char *token2 = strtok(str2, ",;");
  while (token1 != S21_NULL && token2 != NULL) {
    ck_assert_str_eq(token1, token2);
    token1 = s21_strtok(S21_NULL, ",:");
    token2 = strtok(NULL, ",:");
  }
  ck_assert_ptr_eq(token1, token2);
}
END_TEST

START_TEST(test_s21_strtok_both_null) {
  ck_assert_ptr_eq(s21_strtok(S21_NULL, ","), strtok(NULL, ","));
}
END_TEST

START_TEST(test_s21_strtok_delim_null) {
  char str[] = "abc";
  ck_assert_ptr_eq(s21_strtok(str, S21_NULL), S21_NULL);
}
END_TEST

START_TEST(test_s21_strtok_last_token_no_delim) {
  char str1[] = "lasttoken";
  char str2[] = "lasttoken";
  char *t1 = s21_strtok(str1, ",");
  char *t2 = strtok(str2, ",");
  ck_assert_str_eq(t1, t2);
  t1 = s21_strtok(S21_NULL, ",");
  t2 = strtok(NULL, ",");
  ck_assert_ptr_eq(t1, t2);
}
END_TEST

START_TEST(test_s21_sprintf_char) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "Char: %c", 'A');
  sprintf(std_buf, "Char: %c", 'A');
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_int) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "Int: %d", 42);
  sprintf(std_buf, "Int: %d", 42);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_float) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "Float: %.2f", 3.14159);
  sprintf(std_buf, "Float: %.2f", 3.14159);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_string) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "String: %s", "test");
  sprintf(std_buf, "String: %s", "test");
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_percent) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "Percent: %%");
  sprintf(std_buf, "Percent: %%");
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_width) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%10d", 42);
  sprintf(std_buf, "%10d", 42);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_negative_int) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%d", -42);
  sprintf(std_buf, "%d", -42);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_precision_float) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%.3f", 3.14159);
  sprintf(std_buf, "%.3f", 3.14159);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_null_string) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%s", "");
  sprintf(std_buf, "%s", "");
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_zero_int) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%d", 0);
  sprintf(std_buf, "%d", 0);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_flag_plus) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%+d", 42);
  sprintf(std_buf, "%+d", 42);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_flag_space) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "% d", 42);
  sprintf(std_buf, "% d", 42);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_flag_zero) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%010d", 42);
  sprintf(std_buf, "%010d", 42);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_negative_float) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%.2f", -3.14159);
  sprintf(std_buf, "%.2f", -3.14159);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_width_precision) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%10.3f", 3.14159);
  sprintf(std_buf, "%10.3f", 3.14159);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_minus_flag) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%-10d", 42);
  sprintf(std_buf, "%-10d", 42);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_nan) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%f", NAN);
  sprintf(std_buf, "%f", NAN);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_inf) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%f", INFINITY);
  sprintf(std_buf, "%f", INFINITY);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_sprintf_neg_inf) {
  char s21_buf[256] = {0};
  char std_buf[256] = {0};
  s21_sprintf(s21_buf, "%f", -INFINITY);
  sprintf(std_buf, "%f", -INFINITY);
  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(test_s21_to_upper) {
  char *result = s21_to_upper("hello");
  char *expected = "HELLO";
  ck_assert_str_eq(result, expected);
  free(result);
  result = s21_to_upper("");
  ck_assert_str_eq(result, "");
  free(result);
  result = s21_to_upper(NULL);
  ck_assert_ptr_eq(result, NULL);
  result = s21_to_upper("abc123 ABC! \t\n\r");
  char *expected_special = "ABC123 ABC! \t\n\r";
  ck_assert_str_eq(result, expected_special);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_no_lower) {
  char *result = s21_to_upper("123ABC!@#");
  char *expected = "123ABC!@#";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_no_letters) {
  char *result = s21_to_upper("123!@#");
  char *expected = "123!@#";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_mixed_case) {
  char *result = s21_to_upper("HeLLo WoRLd");
  char *expected = "HELLO WORLD";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_all_upper) {
  char *result = s21_to_upper("HELLO WORLD");
  char *expected = "HELLO WORLD";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_with_numbers) {
  char *result = s21_to_upper("12345");
  char *expected = "12345";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_with_special_chars) {
  char *result = s21_to_upper("!@#$%^&*()");
  char *expected = "!@#$%^&*()";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_with_spaces) {
  char *result = s21_to_upper("   ");
  char *expected = "   ";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_with_mixed_special_chars) {
  char *result = s21_to_upper("aBcDeF!@#xYz");
  char *expected = "ABCDEF!@#XYZ";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_lowercase) {
  char *result = s21_to_upper("abcdefghijklmnopqrstuvwxyz");
  char *expected = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_uppercase) {
  char *result = s21_to_upper("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
  char *expected = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_mixed) {
  char *result = s21_to_upper("aBcDeFgHiJkLmNoPqRsTuVwXyZ");
  char *expected = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_digits_and_special_chars) {
  char *result = s21_to_upper("123!@#$%^&*()");
  char *expected = "123!@#$%^&*()";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_empty_string) {
  char *result = s21_to_upper("");
  char *expected = "";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_to_upper_null) {
  char *result = s21_to_upper(NULL);
  ck_assert_ptr_eq(result, NULL);
}
END_TEST

START_TEST(test_s21_to_lower) {
  char *result = s21_to_lower("HELLO");
  char *expected = "hello";
  ck_assert_str_eq(result, expected);
  free(result);
  result = s21_to_lower("");
  ck_assert_str_eq(result, "");
  free(result);
  result = s21_to_lower(NULL);
  ck_assert_ptr_eq(result, NULL);
}
END_TEST

START_TEST(test_s21_to_lower_no_upper) {
  char *result = s21_to_lower("hello123");
  char *expected = "hello123";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_insert) {
  char *result = s21_insert("Hello", "World", 5);
  ck_assert_str_eq(result, "HelloWorld");
  free(result);
  result = s21_insert("Hello", "World", 0);
  ck_assert_str_eq(result, "WorldHello");
  free(result);
  result = s21_insert(NULL, "World", 0);
  ck_assert_ptr_eq(result, NULL);
  result = s21_insert("Hello", NULL, 0);
  ck_assert_ptr_eq(result, NULL);
  result = s21_insert("Hi", "x", 10);
  ck_assert_ptr_eq(result, NULL);
  result = s21_insert("abcdef", "XYZ", 3);
  ck_assert_str_eq(result, "abcXYZdef");
  free(result);
  result = s21_insert("abc", "def", 3);
  ck_assert_str_eq(result, "abcdef");
  free(result);
  result = s21_insert("abc", "", 1);
  ck_assert_str_eq(result, "abc");
  free(result);
  result = s21_insert("", "abc", 0);
  ck_assert_str_eq(result, "abc");
  free(result);
  result = s21_insert("", "a", 1);
  ck_assert_ptr_eq(result, NULL);
}
END_TEST

START_TEST(test_s21_trim) {
  char *result = s21_trim("  Hello  ", " ");
  char *expected = "Hello";
  ck_assert_str_eq(result, expected);
  free(result);
  result = s21_trim("**Hello**", "*");
  expected = "Hello";
  ck_assert_str_eq(result, expected);
  free(result);
  result = s21_trim("", " ");
  ck_assert_str_eq(result, "");
  free(result);
  result = s21_trim(NULL, " ");
  ck_assert_ptr_eq(result, NULL);
  result = s21_trim("Hello", NULL);
  ck_assert_ptr_eq(result, NULL);
  result = s21_trim("##", "##");
  expected = "";
  ck_assert_str_eq(result, expected);
  free(result);
  result = s21_trim("#a#", "#");
  expected = "a";
  ck_assert_str_eq(result, expected);
  free(result);
  result = s21_trim("#a", "#a");
  expected = "";
  ck_assert_str_eq(result, expected);
  free(result);
  result = s21_trim("", "#");
  expected = "";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_trim_empty_delim) {
  char *result = s21_trim("  Hello  ", "");
  char *expected = "  Hello  ";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_trim_all_trimmed) {
  char *result = s21_trim("###", "#");
  char *expected = "";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_trim_single_trimmed) {
  char *result = s21_trim(" ", " ");
  char *expected = "";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_trim_zero_after_partial) {
  char *result = s21_trim(" ", " ");
  char *expected = "";
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_s21_sscanf_char) {
  char c1, c2;
  s21_sscanf("A", "%c", &c1);
  sscanf("A", "%c", &c2);
  ck_assert_int_eq(c1, c2);
}
END_TEST

START_TEST(test_s21_sscanf_int) {
  int n1, n2;
  s21_sscanf("42", "%d", &n1);
  sscanf("42", "%d", &n2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_s21_sscanf_uint) {
  unsigned int u1, u2;
  s21_sscanf("42", "%u", &u1);
  sscanf("42", "%u", &u2);
  ck_assert_int_eq(u1, u2);
}
END_TEST

START_TEST(test_s21_sscanf_float) {
  float f1, f2;
  s21_sscanf("3.14159", "%f", &f1);
  sscanf("3.14159", "%f", &f2);
  ck_assert_float_eq(f1, f2);
}
END_TEST

START_TEST(test_s21_sscanf_string) {
  char s1[256] = {0}, s2[256] = {0};
  s21_sscanf("test", "%s", s1);
  sscanf("test", "%s", s2);
  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_s21_sscanf_percent) {
  int count1 = s21_sscanf("%%", "%%");
  int count2 = sscanf("%%", "%%");
  ck_assert_int_eq(count1, count2);
}
END_TEST

START_TEST(test_s21_sscanf_width) {
  char s1[256] = {0}, s2[256] = {0};
  s21_sscanf("test", "%2s", s1);
  sscanf("test", "%2s", s2);
  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_s21_sscanf_negative_int) {
  int n1, n2;
  s21_sscanf("-42", "%d", &n1);
  sscanf("-42", "%d", &n2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_s21_sscanf_hex) {
  unsigned int x1, x2;
  s21_sscanf("2a", "%x", &x1);
  sscanf("2a", "%x", &x2);
  ck_assert_int_eq(x1, x2);
}
END_TEST

START_TEST(test_s21_sscanf_oct) {
  unsigned int o1, o2;
  s21_sscanf("52", "%o", &o1);
  sscanf("52", "%o", &o2);
  ck_assert_int_eq(o1, o2);
}
END_TEST

START_TEST(test_s21_sscanf_pointer) {
  void *p1, *p2;
  s21_sscanf("0x2a", "%p", &p1);
  sscanf("0x2a", "%p", &p2);
  ck_assert_ptr_eq(p1, p2);
}
END_TEST

START_TEST(test_s21_sscanf_n) {
  int n1, n2;
  s21_sscanf("42", "%d%n", &n1, &n2);
  ck_assert_int_eq(n1, 42);
  ck_assert_int_eq(n2, 2);
}
END_TEST

START_TEST(test_s21_sscanf_suppress) {
  int n1, n2;
  s21_sscanf("42 123", "%*d %d", &n1);
  sscanf("42 123", "%*d %d", &n2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_s21_sscanf_long_int) {
  long l1, l2;
  s21_sscanf("4294967296", "%ld", &l1);
  sscanf("4294967296", "%ld", &l2);
  ck_assert_int_eq(l1, l2);
}
END_TEST

START_TEST(test_s21_sscanf_short_int) {
  short s1, s2;
  s21_sscanf("42", "%hd", &s1);
  sscanf("42", "%hd", &s2);
  ck_assert_int_eq(s1, s2);
}
END_TEST

START_TEST(test_s21_sscanf_long_double) {
  long double ld1, ld2;
  s21_sscanf("3.14159265358979323846", "%Lf", &ld1);
  sscanf("3.14159265358979323846", "%Lf", &ld2);
  ck_assert_ldouble_eq(ld1, ld2);
}
END_TEST

START_TEST(test_s21_sscanf_mixed) {
  char c1, c2;
  int n1, n2;
  float f1, f2;
  char s1[256] = {0}, s2[256] = {0};
  s21_sscanf("A 42 3.14 test", "%c %d %f %s", &c1, &n1, &f1, s1);
  sscanf("A 42 3.14 test", "%c %d %f %s", &c2, &n2, &f2, s2);
  ck_assert_int_eq(c1, c2);
  ck_assert_int_eq(n1, n2);
  ck_assert_float_eq(f1, f2);
  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_s21_sscanf_nan) {
  float f1, f2;
  s21_sscanf("nan", "%f", &f1);
  sscanf("nan", "%f", &f2);
  ck_assert(isnan(f1) && isnan(f2));
}
END_TEST

START_TEST(test_s21_sscanf_inf) {
  float f1, f2;
  s21_sscanf("inf", "%f", &f1);
  sscanf("inf", "%f", &f2);
  ck_assert(isinf(f1) && isinf(f2));
}
END_TEST

START_TEST(test_s21_sscanf_width_star) {
  char s1[256] = {0}, s2[256] = {0};
  s21_sscanf("test", "%*s");
  sscanf("test", "%*s");
  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_s21_sscanf_empty_string) {
  int n1, n2;
  int count1 = s21_sscanf("", "%d", &n1);
  int count2 = sscanf("", "%d", &n2);
  ck_assert_int_eq(count1, count2);
}
END_TEST

START_TEST(test_s21_sscanf_no_match) {
  int n1, n2;
  int count1 = s21_sscanf("abc", "%d", &n1);
  int count2 = sscanf("abc", "%d", &n2);
  ck_assert_int_eq(count1, count2);
}
END_TEST

START_TEST(test_s21_sscanf_multiple_n) {
  int n1, n2, m1, m2;
  s21_sscanf("42 123", "%d%n %d%n", &n1, &m1, &n2, &m2);
  ck_assert_int_eq(n1, 42);
  ck_assert_int_eq(n2, 123);
  ck_assert_int_eq(m1, 2);
  ck_assert_int_eq(m2, 6);
}
END_TEST

START_TEST(test_s21_sscanf_hex_prefix) {
  unsigned int x1, x2;
  s21_sscanf("0x2a", "%x", &x1);
  sscanf("0x2a", "%x", &x2);
  ck_assert_int_eq(x1, x2);
}
END_TEST

START_TEST(test_s21_sscanf_hex_auto) {
  unsigned int x1, x2;
  s21_sscanf("0x2a", "%i", &x1);
  sscanf("0x2a", "%i", &x2);
  ck_assert_int_eq(x1, x2);
}
END_TEST

START_TEST(test_s21_sscanf_oct_auto) {
  unsigned int o1, o2;
  s21_sscanf("052", "%i", &o1);
  sscanf("052", "%i", &o2);
  ck_assert_int_eq(o1, o2);
}
END_TEST

START_TEST(test_s21_sscanf_float_exp) {
  float f1, f2;
  s21_sscanf("1.23e-4", "%f", &f1);
  sscanf("1.23e-4", "%f", &f2);
  ck_assert_float_eq(f1, f2);
}
END_TEST

START_TEST(test_s21_sscanf_char_match) {
  int count1 = s21_sscanf("abc", "abc");
  int count2 = sscanf("abc", "abc");
  ck_assert_int_eq(count1, count2);
}
END_TEST

START_TEST(test_s21_sscanf_char_mismatch) {
  int count1 = s21_sscanf("abc", "xyz");
  int count2 = sscanf("abc", "xyz");
  ck_assert_int_eq(count1, count2);
}
END_TEST

START_TEST(test_s21_sscanf_width_arg) {
  int count1 = s21_sscanf("12345", "%*3d");
  int count2 = sscanf("12345", "%*3d");
  ck_assert_int_eq(count1, count2);
}
END_TEST

START_TEST(test_s21_sscanf_ushort) {
  unsigned short u1, u2;
  s21_sscanf("42", "%hu", &u1);
  sscanf("42", "%hu", &u2);
  ck_assert_int_eq(u1, u2);
}
END_TEST

START_TEST(test_s21_sscanf_ulong) {
  unsigned long u1, u2;
  s21_sscanf("4294967296", "%lu", &u1);
  sscanf("4294967296", "%lu", &u2);
  ck_assert_int_eq(u1, u2);
}
END_TEST

START_TEST(test_s21_sscanf_space_chars) {
  char s1[256] = {0}, s2[256] = {0};
  int count1 = s21_sscanf("\r\f\vtest", "%s", s1);
  int count2 = sscanf("\r\f\vtest", "%s", s2);
  ck_assert_int_eq(count1, count2);
  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_s21_sscanf_invalid_base) {
  int n1, n2;
  int count1 = s21_sscanf("abc", "%i", &n1);
  int count2 = sscanf("abc", "%i", &n2);
  ck_assert_int_eq(count1, count2);
}
END_TEST

START_TEST(test_s21_sscanf_hex_explicit) {
  unsigned int x1, x2;
  s21_sscanf("0x2a", "%x", &x1);
  sscanf("0x2a", "%x", &x2);
  ck_assert_int_eq(x1, x2);
}
END_TEST

START_TEST(test_s21_sscanf_int_invalid_digit) {
  int n1, n2;
  int count1 = s21_sscanf("12g", "%d", &n1);
  int count2 = sscanf("12g", "%d", &n2);
  ck_assert_int_eq(count1, count2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_s21_sscanf_uint_hex_auto) {
  unsigned int x1, x2;
  s21_sscanf("0x2a", "%i", &x1);
  sscanf("0x2a", "%i", &x2);
  ck_assert_int_eq(x1, x2);
}
END_TEST

START_TEST(test_s21_sscanf_uint_oct_auto) {
  unsigned int o1, o2;
  s21_sscanf("052", "%i", &o1);
  sscanf("052", "%i", &o2);
  ck_assert_int_eq(o1, o2);
}
END_TEST

START_TEST(test_s21_sscanf_uint_no_prefix) {
  unsigned int u1, u2;
  s21_sscanf("123", "%i", &u1);
  sscanf("123", "%i", &u2);
  ck_assert_int_eq(u1, u2);
}
END_TEST

START_TEST(test_s21_sscanf_uint_invalid_digit) {
  unsigned int u1, u2;
  int count1 = s21_sscanf("12g", "%u", &u1);
  int count2 = sscanf("12g", "%u", &u2);
  ck_assert_int_eq(count1, count2);
  ck_assert_int_eq(u1, u2);
}
END_TEST

START_TEST(test_s21_sscanf_float_positive) {
  float f1, f2;
  s21_sscanf("+3.14159", "%f", &f1);
  sscanf("+3.14159", "%f", &f2);
  ck_assert_float_eq(f1, f2);
}
END_TEST

START_TEST(test_s21_sscanf_float_exp_positive) {
  float f1, f2;
  s21_sscanf("1.23e+4", "%f", &f1);
  sscanf("1.23e+4", "%f", &f2);
  ck_assert_float_eq(f1, f2);
}
END_TEST

START_TEST(test_s21_sscanf_end_of_string_non_char) {
  int n1, n2;
  int count1 = s21_sscanf("42 ", "%d %d", &n1, &n2);
  int count2 = sscanf("42 ", "%d %d", &n1, &n2);
  ck_assert_int_eq(count1, count2);
}
END_TEST

START_TEST(test_s21_sscanf_space_chars_all) {
  char s1[256] = {0}, s2[256] = {0};
  int count1 = s21_sscanf(" \r\n\t\f\vtest", "%s", s1);
  int count2 = sscanf(" \r\n\t\f\vtest", "%s", s2);
  ck_assert_int_eq(count1, count2);
  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_s21_sscanf_hex_explicit_prefix) {
  unsigned int x1, x2;
  int count1 = s21_sscanf("0x2a", "%x", &x1);
  int count2 = sscanf("0x2a", "%x", &x2);
  ck_assert_int_eq(count1, count2);
  ck_assert_int_eq(x1, x2);
}
END_TEST

START_TEST(test_s21_sscanf_int_invalid_digit_break) {
  int n1, n2;
  int count1 = s21_sscanf("12g", "%d", &n1);
  int count2 = sscanf("12g", "%d", &n2);
  ck_assert_int_eq(count1, count2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_s21_sscanf_uint_hex_auto_prefix) {
  unsigned int x1, x2;
  int count1 = s21_sscanf("0x2a", "%i", &x1);
  int count2 = sscanf("0x2a", "%i", &x2);
  ck_assert_int_eq(count1, count2);
  ck_assert_int_eq(x1, x2);
}
END_TEST

START_TEST(test_s21_sscanf_uint_oct_auto_prefix) {
  unsigned int o1, o2;
  int count1 = s21_sscanf("052", "%i", &o1);
  int count2 = sscanf("052", "%i", &o2);
  ck_assert_int_eq(count1, count2);
  ck_assert_int_eq(o1, o2);
}
END_TEST

START_TEST(test_s21_sscanf_uint_no_prefix_base) {
  unsigned int u1, u2;
  int count1 = s21_sscanf("123", "%i", &u1);
  int count2 = sscanf("123", "%i", &u2);
  ck_assert_int_eq(count1, count2);
  ck_assert_int_eq(u1, u2);
}
END_TEST

START_TEST(test_s21_sscanf_uint_invalid_digit_break) {
  unsigned int u1, u2;
  int count1 = s21_sscanf("12g", "%u", &u1);
  int count2 = sscanf("12g", "%u", &u2);
  ck_assert_int_eq(count1, count2);
  ck_assert_int_eq(u1, u2);
}
END_TEST

START_TEST(test_s21_sscanf_float_negative) {
  float f1, f2;
  int count1 = s21_sscanf("-3.14159", "%f", &f1);
  int count2 = sscanf("-3.14159", "%f", &f2);
  ck_assert_float_eq(f1, f2);
  ck_assert_int_eq(count1, count2);
}
END_TEST

START_TEST(test_s21_sscanf_percent_mismatch) {
  int count1 = s21_sscanf("abc", "%%");
  int count2 = sscanf("abc", "%%");
  ck_assert_int_eq(count1, count2);
}
END_TEST

Suite *s21_string_suite(void) {
  Suite *s = suite_create("s21_string");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_s21_strerror);

  tcase_add_test(tc, s21_strsuspence);
  tcase_add_test(tc, test_s21_memchr_normal);
  tcase_add_test(tc, test_s21_memchr_edge_cases);
  tcase_add_test(tc, test_s21_memcmp_normal);
  tcase_add_test(tc, test_s21_memcmp_partial_compare);
  tcase_add_test(tc, test_s21_memcpy_normal);
  tcase_add_test(tc, test_s21_memcpy_edge_cases);
  tcase_add_test(tc, test_s21_memset_empty);
  tcase_add_test(tc, test_s21_memset_normal);
  tcase_add_test(tc, test_s21_memset_edge_cases);
  tcase_add_test(tc, test_s21_strncat_empty);
  tcase_add_test(tc, test_s21_strncat_string);
  tcase_add_test(tc, test_s21_strchr_abra);
  tcase_add_test(tc, strncmp_1);
  tcase_add_test(tc, strncmp_2_str1_is_bigger);
  tcase_add_test(tc, strncmp_3_str2_is_bigger);
  tcase_add_test(tc, strncmp_4_str1_is_emty);
  tcase_add_test(tc, strncmp_5_str2_is_emty);
  tcase_add_test(tc, strncmp_6_str1_spec_char);
  tcase_add_test(tc, strncmp_7_str1_eq_short);
  tcase_add_test(tc, test_s21_strncmp_empty);
  tcase_add_test(tc, test_s21_strncmp_byte);
  tcase_add_test(tc, test_s21_strncmp_ahoy);
  tcase_add_test(tc, test_s21_strncmp_ahoy2);
  tcase_add_test(tc, test_s21_strncmp_null_or_zero);
  tcase_add_test(tc, test_s21_strncpy_empty);
  tcase_add_test(tc, test_s21_strncpy_empty_src);
  tcase_add_test(tc, test_s21_strncpy_string);
  tcase_add_test(tc, test_s21_strncpy_n_zero);
  tcase_add_test(tc, test_s21_strlen_normal);
  tcase_add_test(tc, test_s21_strlen_long_string);
  tcase_add_test(tc, test_s21_strpbrk_normal);
  tcase_add_test(tc, test_s21_strpbrk_empty_null);
  tcase_add_test(tc, test_s21_strpbrk_repeated_chars);
  tcase_add_test(tc, test_s21_strrchr_normal);
  tcase_add_test(tc, test_s21_strrchr_empty);
  tcase_add_test(tc, test_s21_strrchr_abobasnutAs);
  tcase_add_test(tc, test_s21_strstr_normal);
  tcase_add_test(tc, test_s21_strtok_normal);
  tcase_add_test(tc, test_s21_strtok_both_null);
  tcase_add_test(tc, test_s21_strtok_delim_null);
  tcase_add_test(tc, test_s21_strtok_last_token_no_delim);
  tcase_add_test(tc, test_s21_sprintf_char);
  tcase_add_test(tc, test_s21_sprintf_int);
  tcase_add_test(tc, test_s21_sprintf_float);
  tcase_add_test(tc, test_s21_sprintf_string);
  tcase_add_test(tc, test_s21_sprintf_percent);
  tcase_add_test(tc, test_s21_sprintf_width);
  tcase_add_test(tc, test_s21_sprintf_negative_int);
  tcase_add_test(tc, test_s21_sprintf_precision_float);
  tcase_add_test(tc, test_s21_sprintf_null_string);
  tcase_add_test(tc, test_s21_sprintf_zero_int);
  tcase_add_test(tc, test_s21_sprintf_flag_plus);
  tcase_add_test(tc, test_s21_sprintf_flag_space);
  tcase_add_test(tc, test_s21_sprintf_flag_zero);
  tcase_add_test(tc, test_s21_sprintf_negative_float);
  tcase_add_test(tc, test_s21_sprintf_width_precision);
  tcase_add_test(tc, test_s21_sprintf_minus_flag);
  tcase_add_test(tc, test_s21_sprintf_nan);
  tcase_add_test(tc, test_s21_sprintf_inf);
  tcase_add_test(tc, test_s21_sprintf_neg_inf);
  tcase_add_test(tc, test_s21_to_upper);
  tcase_add_test(tc, test_s21_to_upper_no_lower);
  tcase_add_test(tc, test_s21_to_upper_no_letters);
  tcase_add_test(tc, test_s21_to_upper_mixed_case);
  tcase_add_test(tc, test_s21_to_upper_all_upper);
  tcase_add_test(tc, test_s21_to_upper_with_numbers);
  tcase_add_test(tc, test_s21_to_upper_with_special_chars);
  tcase_add_test(tc, test_s21_to_upper_with_spaces);
  tcase_add_test(tc, test_s21_to_upper_with_mixed_special_chars);
  tcase_add_test(tc, test_s21_to_upper_lowercase);
  tcase_add_test(tc, test_s21_to_upper_uppercase);
  tcase_add_test(tc, test_s21_to_upper_mixed);
  tcase_add_test(tc, test_s21_to_upper_digits_and_special_chars);
  tcase_add_test(tc, test_s21_to_upper_empty_string);
  tcase_add_test(tc, test_s21_to_upper_null);
  tcase_add_test(tc, test_s21_to_lower);
  tcase_add_test(tc, test_s21_to_lower_no_upper);
  tcase_add_test(tc, test_s21_insert);
  tcase_add_test(tc, test_s21_trim);
  tcase_add_test(tc, test_s21_trim_empty_delim);
  tcase_add_test(tc, test_s21_trim_all_trimmed);
  tcase_add_test(tc, test_s21_trim_single_trimmed);
  tcase_add_test(tc, test_s21_trim_zero_after_partial);
  tcase_add_test(tc, test_s21_sscanf_char);
  tcase_add_test(tc, test_s21_sscanf_int);
  tcase_add_test(tc, test_s21_sscanf_uint);
  tcase_add_test(tc, test_s21_sscanf_float);
  tcase_add_test(tc, test_s21_sscanf_string);
  tcase_add_test(tc, test_s21_sscanf_percent);
  tcase_add_test(tc, test_s21_sscanf_width);
  tcase_add_test(tc, test_s21_sscanf_negative_int);
  tcase_add_test(tc, test_s21_sscanf_hex);
  tcase_add_test(tc, test_s21_sscanf_oct);
  tcase_add_test(tc, test_s21_sscanf_pointer);
  tcase_add_test(tc, test_s21_sscanf_n);
  tcase_add_test(tc, test_s21_sscanf_suppress);
  tcase_add_test(tc, test_s21_sscanf_long_int);
  tcase_add_test(tc, test_s21_sscanf_short_int);
  tcase_add_test(tc, test_s21_sscanf_long_double);
  tcase_add_test(tc, test_s21_sscanf_mixed);
  tcase_add_test(tc, test_s21_sscanf_nan);
  tcase_add_test(tc, test_s21_sscanf_inf);
  tcase_add_test(tc, test_s21_sscanf_width_star);
  tcase_add_test(tc, test_s21_sscanf_empty_string);
  tcase_add_test(tc, test_s21_sscanf_no_match);
  tcase_add_test(tc, test_s21_sscanf_multiple_n);
  tcase_add_test(tc, test_s21_sscanf_hex_prefix);
  tcase_add_test(tc, test_s21_sscanf_hex_auto);
  tcase_add_test(tc, test_s21_sscanf_oct_auto);
  tcase_add_test(tc, test_s21_sscanf_float_exp);
  tcase_add_test(tc, test_s21_sscanf_char_match);
  tcase_add_test(tc, test_s21_sscanf_char_mismatch);
  tcase_add_test(tc, test_s21_sscanf_width_arg);
  tcase_add_test(tc, test_s21_sscanf_ushort);

  tcase_add_test(tc, test_s21_sscanf_ulong);
  tcase_add_test(tc, test_s21_sscanf_space_chars);
  tcase_add_test(tc, test_s21_sscanf_invalid_base);
  tcase_add_test(tc, test_s21_sscanf_hex_explicit);
  tcase_add_test(tc, test_s21_sscanf_int_invalid_digit);
  tcase_add_test(tc, test_s21_sscanf_uint_hex_auto);
  tcase_add_test(tc, test_s21_sscanf_uint_oct_auto);
  tcase_add_test(tc, test_s21_sscanf_uint_no_prefix);
  tcase_add_test(tc, test_s21_sscanf_uint_invalid_digit);
  tcase_add_test(tc, test_s21_sscanf_float_positive);
  tcase_add_test(tc, test_s21_sscanf_float_exp_positive);
  tcase_add_test(tc, test_s21_sscanf_end_of_string_non_char);
  tcase_add_test(tc, test_s21_sscanf_space_chars_all);
  tcase_add_test(tc, test_s21_sscanf_hex_explicit_prefix);
  tcase_add_test(tc, test_s21_sscanf_int_invalid_digit_break);
  tcase_add_test(tc, test_s21_sscanf_uint_hex_auto_prefix);
  tcase_add_test(tc, test_s21_sscanf_uint_oct_auto_prefix);
  tcase_add_test(tc, test_s21_sscanf_uint_no_prefix_base);
  tcase_add_test(tc, test_s21_sscanf_uint_invalid_digit_break);
  tcase_add_test(tc, test_s21_sscanf_float_negative);
  tcase_add_test(tc, test_s21_sscanf_percent_mismatch);

  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  Suite *s = s21_string_suite();
  SRunner *sr = srunner_create(s);
  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_NORMAL);
  int failures = srunner_ntests_failed(sr);
  srunner_free(sr);
  return failures == 0 ? 0 : 1;
}