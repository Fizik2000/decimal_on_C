#include "../../s21_decimal.h"

int s21_MoPNWSWС(s21_decimal value_1, s21_decimal value_2,
                 s21_decimal *result) {
  for (int i = 0; i < 3; ++i) result->bits[i] = 0;
  int return_value = 0;
  if (s21_get_bit(value_2, 95))
    return_value = s21_AoPNWSWС(*result, value_1, result);

  int flag = 0;
  for (int i = 94; i >= 0; --i) {
    if (s21_get_bit(value_1, 0)) flag = 1;
    s21_decimal_shift_to_left(&value_1, 1);
    if (s21_get_bit(value_2, i)) {
      return_value = s21_AoPNWSWС(*result, value_1, result);
      if (flag == 1) return_value = 1;
      if (return_value != 0) i = -1;
    }
  }
  return return_value;
}