#include "../../s21_decimal.h"

int s21_DoPNWSWС(s21_decimal value_1, s21_decimal value_2,
                 s21_decimal *result) {
  for (int i = 0; i < 3; ++i) result->bits[i] = 0;

  int k = 0;
  for (int i = 95; i >= 0; --i) {
    if (s21_get_bit(value_1, i) + k - s21_get_bit(value_2, i) < 0) {
      int y = i;
      for (; s21_get_bit(value_1, y) == 0; --y)
        s21_set_bit_to_opposite(&value_1, y);
      s21_set_bit_to_opposite(&value_1, y);
      k = 1;
    }

    if (s21_get_bit(value_1, i) + k - s21_get_bit(value_2, i) == 1)
      s21_set_bit_to_1(result, i);
    k = 0;
  }
  return 0;
}