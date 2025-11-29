#include "../../s21_decimal.h"

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_decimal result2 = {{0, 0, 0, 0}};
  int return_value = 0;

  if (s21_is_correct_decimal(value_1) == 0)
    return_value = 4;
  else if (s21_is_correct_decimal(value_2) == 0)
    return_value = 4;
  else if (result == NULL)
    return_value = 4;

  if (return_value == 0) {
    int value_1_sign = s21_get_bit_for_bits3(value_1.bits[3], 31);
    int value_2_sign = s21_get_bit_for_bits3(value_2.bits[3], 31);
    int scaling =
        s21_get_scaling_factor(value_1) + s21_get_scaling_factor(value_2);
    value_1.bits[3] = 0;
    value_2.bits[3] = 0;

    return_value = s21_column_mul(value_1, value_2, &result2, &scaling);

    if (return_value == 0) {
      s21_set_scaling_factor(&result2, scaling);
      if (value_1_sign != value_2_sign)
        s21_set_bit_to_1_for_bits3(&(result2.bits[3]), 31);
    } else if (return_value == 1 && value_1_sign != value_2_sign)
      return_value = 2;
  }
  if (return_value == 0) {
    for (int i = 0; i < 4; ++i) result->bits[i] = result2.bits[i];
  }

  return return_value;
}