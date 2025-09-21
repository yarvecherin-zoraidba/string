CC = gcc
CFLAGS = -std=c11 -Wall -Werror -Wextra

ifeq ($(shell uname),Linux)
	CF=  -lm
	TEST_LIBS = -lcheck -lsubunit -lm
else
	TEST_LIBS = -lcheck
	CF =
endif
GCOV_FLAGS = --coverage

LIB_SRCS = my_string.c my_sscanf.c my_sprintf.c
LIB_OBJ = $(LIB_SRCS:.c=.o)

TEST_SRCS = test_main.c test_my_string.c test_my_sscanf.c test_my_sprintf.c 
TEST_OBJ = $(TEST_SRCS:.c=.o)

TARGET = my_tests



all: my_string.a

my_string.a: $(LIB_OBJ)
	ar rcs $@ $^

$(TARGET): $(TEST_OBJ) my_string.a
	$(CC) $(CFLAGS) $^ -o $@ $(TEST_LIBS) 

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(CF)

test: $(TARGET)
	./$(TARGET)

gcov_report: 
	$(CC) $(CFLAGS) $(GCOV_FLAGS) my_string.c my_sscanf.c my_sprintf.c test_my_string.c test_my_sscanf.c test_my_sprintf.c test_main.c -o my_tests $(TEST_LIBS)
	./my_tests
	lcov -t "$(TARGET)" -c -d . --no-external -o report.info
	genhtml -o html_report report.info

check_code:
	clang-format -n *.c *.h
	cppcheck --enable=all --check-level=exhaustive --suppress=missingIncludeSystem *.c *.h

clean:
	rm -rf *.o *.a $(TARGET) *.gc* *.info html_report

rebuild: clean all
