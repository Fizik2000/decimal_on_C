#include "../../s21_decimal.h"

int s21_column_mul(s21_decimal value_1, s21_decimal value_2,
                   s21_decimal* result, int* scaling) {
  int last_digit = 0;
  int number_divide = 0;
  int last_sum = 0;
  int previous_last_sum = 0;
  int to_add = 0;
  int return_value = 0;
  s21_decimal value_for_add = {{0, 0, 0, 0}};
  s21_decimal nol = {{0, 0, 0, 0}};
  for (int flag = 1; flag == 1;) {
    flag = 0;

    s21_decimal q = value_2;
    for (int number_mul = 0; s21_is_not_equal(q, nol);
         s21_Divide_by_ten_oPNWSWС(&q), ++number_mul) {
      for (int i = 0; i < 4; ++i) value_for_add.bits[i] = 0;

      if (s21_mul_on_digit_for_column(value_1, s21_get_last_digit(q),
                                      number_mul, number_divide, &value_for_add,
                                      &last_sum) == 0) {
        if (s21_AoPNWSWС(*result, value_for_add, result) == 0) {
        } else
          flag = 1;
      } else
        flag = 1;
    }  // end multiplication

    if (flag != 1) {
      s21_decimal a = {{0, 0, 0, 0}};
      s21_decimal plus = {{to_add, 0, 0, 0}};
      if (s21_AoPNWSWС(*result, plus, &a) == 1)
        flag = 1;
      else
        *result = a;
    }
    if (flag != 1) {
      s21_decimal one = {{1, 0, 0, 0}};
      if (last_digit > 5) {
        if (s21_AoPNWSWС(*result, one, result) == 1) flag = 1;
      } else if (last_digit == 5 && (s21_get_last_digit(*result)) % 2 == 1) {
        if (s21_AoPNWSWС(*result, one, result) == 1) flag = 1;
      }
    }
    if (flag == 1) {
      last_digit = (previous_last_sum / 10 + last_sum) % 10;
      ++number_divide;
      for (int i = 0; i < 4; ++i) result->bits[i] = 0;
      --(*scaling);
    }
    to_add = (previous_last_sum / 10 + last_sum) / 10;
    previous_last_sum = last_sum;
    last_sum = 0;
  }

  if (*scaling < 0) {
    return_value = 1;
  }
  return return_value;
}