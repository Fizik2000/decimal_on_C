#include "../../s21_decimal.h"

int s21_AoPNWSWС(s21_decimal value_1, s21_decimal value_2,
                 s21_decimal *result) {
  for (int i = 0; i < 3; ++i) result->bits[i] = 0;
  int k = 0;
  int return_value = 0;
  for (int i = 95; i >= 0; --i) {
    if (s21_get_bit(value_1, i) + s21_get_bit(value_2, i) + k == 3) {
      s21_set_bit_to_1(result, i);
      k = 1;
    } else if (s21_get_bit(value_1, i) + s21_get_bit(value_2, i) + k == 2)
      k = 1;
    else if (s21_get_bit(value_1, i) + s21_get_bit(value_2, i) + k == 1) {
      s21_set_bit_to_1(result, i);
      k = 0;
    } else
      k = 0;
  }
  if (k != 0) return_value = 1;
  return return_value;
}