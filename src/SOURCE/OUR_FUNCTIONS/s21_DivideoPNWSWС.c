#include "../../s21_decimal.h"

s21_decimal s21_DivideoPNWSWС(s21_decimal value_1, s21_decimal value_2,
                              s21_decimal *result) {
  int e = 0;
  if (s21_is_equal(value_1, value_2)) e = 1;
  int flag = 0;
  for (int i = 0; i < 3; ++i) result->bits[i] = 0;
  value_1.bits[3] = 0;
  value_2.bits[3] = 0;

  while (s21_is_greater_or_equal(value_1, value_2)) {
    s21_decimal two_degree = {{1, 0, 0, 0}};
    s21_decimal q = value_2;

    flag = 0;
    while (s21_is_greater_or_equal(value_1, q) && flag == 0) {
      s21_decimal_shift_to_left(&q, 1);
      s21_decimal_shift_to_left(&two_degree, 1);
      if (s21_get_bit(q, 0)) flag = 1;
    }

    s21_decimal_shift_to_right(&q, 1);
    s21_decimal_shift_to_right(&two_degree, 1);

    s21_DoPNWSWС(value_1, q, &value_1);
    s21_AoPNWSWС(*result, two_degree, result);
  }

  if (e == 1) {
    for (int i = 0; i < 4; ++i) value_1.bits[i] = 0;
  }
  return value_1;
}