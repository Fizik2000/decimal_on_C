CFLAGS = -Wall -Wextra -Werror -std=c11 # -pedantic -fsanitize=address -fsanitize=undefined
CHECKFLAGS = -lcheck -lm -lpthread -lrt -lsubunit


all: s21_decimal.a


s21_decimal.a:
	gcc $(CFLAGS) -c SOURCE/OUR_FUNCTIONS/*.c SOURCE/SCHOOL_FUNCTIONS/*.c
	ar cr s21_decimal.a *.o
# r: добавление файлов в архив,
# c: создание архива, если он не существует,
	rm *.o

test: s21_decimal.a
	checkmk clean_mode=1 UNIT-TESTS/sirazhudin_tests.check > UNIT-TESTS/sirazhudin_tests.c
	clang-format -i UNIT-TESTS/sirazhudin_tests.c
	clang-format -n UNIT-TESTS/sirazhudin_tests.c
	gcc $(CFLAGS) UNIT-TESTS/sirazhudin_tests.c s21_decimal.a -o sirazhudin_tests.o $(CHECKFLAGS)
	valgrind --tool=memcheck --leak-check=yes --track-origins=yes ./sirazhudin_tests.o
	rm -rf *.a *.o UNIT-TESTS/sirazhudin_tests.c

gcov_report: s21_decimal.a
	checkmk clean_mode=1 UNIT-TESTS/sirazhudin_tests.check > UNIT-TESTS/sirazhudin_tests.c
	clang-format -i UNIT-TESTS/sirazhudin_tests.c
	clang-format -n UNIT-TESTS/sirazhudin_tests.c
	gcc $(CFLAGS) --coverage UNIT-TESTS/sirazhudin_tests.c SOURCE/OUR_FUNCTIONS/*.c SOURCE/SCHOOL_FUNCTIONS/*.c -L. s21_decimal.a $(CHECKFLAGS) -o sirazhudin_tests.o
	./sirazhudin_tests.o
	lcov -t "Test_report" -o test_report.info -c -d .  
	genhtml -o report test_report.info
	rm -rf *.a *.o *.gcno *.info *.gcda UNIT-TESTS/sirazhudin_tests.c
	open ./report/index.html 2>&1 | tee error.log

clang_check:
	clang-format -n *.h SOURCE/OUR_FUNCTIONS/*.c SOURCE/SCHOOL_FUNCTIONS/*.c

clang:
	clang-format -i *.h SOURCE/OUR_FUNCTIONS/*.c SOURCE/SCHOOL_FUNCTIONS/*.c

clean_report:
	rm -rf report

clean:
	rm -rf *.a *.o *.gcno *.gcda