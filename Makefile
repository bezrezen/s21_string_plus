CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -I/usr/include
LDFLAGS = -lcheck -lm -lpthread -lrt
GCOVFLAGS = -fprofile-arcs -ftest-coverage
SRC = s21_strcat.c s21_strcpy.c s21_sprintf.c s21_memchr.c s21_memcmp.c s21_memcpy.c s21_memset.c s21_strncat.c s21_strchr.c s21_strlen.c s21_strncmp.c s21_strncpy.c s21_strpbrk.c s21_strrchr.c s21_strstr.c s21_strtok.c s21_strerror.c s21_strcspn.c s21_to_upper.c s21_to_lower.c s21_insert.c s21_trim.c s21_sscanf.c s21_string_utils.c
OBJ = $(SRC:.c=.o)
TEST_SRC = test_s21_string.c
TEST_OBJ = $(TEST_SRC:.c=.o)

all: s21_string.a test

s21_string.a: $(OBJ)
	ar rcs s21_string.a $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

s21_string_utils.o: s21_string_utils.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TEST_OBJ) s21_string.a
	$(CC) $(TEST_OBJ) s21_string.a $(LDFLAGS) -o test
	./test

gcov_report: s21_string_utils.o
	$(CC) $(CFLAGS) $(GCOVFLAGS) -c $(filter-out s21_string_utils.c, $(SRC)) $(TEST_SRC)
	$(CC) $(GCOVFLAGS) $(filter-out s21_string_utils.o, $(OBJ)) s21_string_utils.o $(TEST_OBJ) $(LDFLAGS) -o report.out
	./report.out
	lcov -t "report" -o coverage.info -c -d . --rc lcov_branch_coverage=1
	lcov --remove coverage.info '*/test_*' '*/s21_string_utils.c' -o filtered_coverage.info --rc lcov_branch_coverage=1 --ignore-errors unused
	genhtml -o ./gcov_report filtered_coverage.info --branch-coverage
	xdg-open ./gcov_report/index.html
	rm -rf *.o *.gcno *.gcda *.info report.out *.gcov

clean:
	rm -rf *.o *.a ./tests/*.o test *.gcno *.gcda *.info report.out *.gcov ./gcov_report
