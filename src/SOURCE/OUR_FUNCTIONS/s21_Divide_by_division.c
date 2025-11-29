#include "../../s21_decimal.h"

s21_decimal s21_Divide_by_division(s21_decimal value_1, s21_decimal value_2,
                                   s21_decimal *result) {
  s21_decimal one = {{1, 0, 0, 0}};
  int value_1_last_digit = 0;
  int number_for_result = 0;
  for (int i = 0; i < 4; ++i) result->bits[i] = 0;

  int last = s21_get_last_digit(value_2);
  s21_Divide_by_ten_oPNWSWС(&value_2);

  int flag = 0;
  while (flag == 0) {
    if (s21_is_less(value_1, value_2))
      flag = 1;
    else if (s21_is_equal(value_1, value_2) && value_1_last_digit < last)
      flag = 1;
    else {
      value_1_last_digit = value_1_last_digit - last;
      s21_DoPNWSWС(value_1, value_2, &value_1);

      if (value_1_last_digit < 0) {
        s21_DoPNWSWС(value_1, one, &value_1);
        value_1_last_digit = 10 + value_1_last_digit;
      }
      ++number_for_result;
    }
  }
  result->bits[0] = number_for_result;
  s21_Multiply_by_ten_oPNWSWС(&value_1);
  s21_decimal dec = {{value_1_last_digit, 0, 0, 0}};
  s21_AoPNWSWС(value_1, dec, &value_1);
  return value_1;
}