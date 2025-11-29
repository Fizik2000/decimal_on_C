#include "../../s21_decimal.h"

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_decimal result2 = {{0, 0, 0, 0}};
  int return_value = 0;

  if (s21_is_correct_decimal(value_1) == 0)
    return_value = 4;
  else if (s21_is_correct_decimal(value_2) == 0)
    return_value = 4;
  else if (result == NULL)
    return_value = 4;

  if (return_value == 0) {
    int sign = 0;
    int value_1_sign = s21_get_bit_for_bits3(value_1.bits[3], 31);
    int value_2_sign = s21_get_bit_for_bits3(value_2.bits[3], 31);

    if (s21_get_bit_for_bits3(value_1.bits[3], 31))
      value_1.bits[3] = value_1.bits[3] ^ 2147483648;
    if (s21_get_bit_for_bits3(value_2.bits[3], 31))
      value_2.bits[3] = value_2.bits[3] ^ 2147483648;

    if (s21_is_greater(value_1, value_2)) {
      if (value_1_sign == 0 && value_2_sign == 0)
        return_value = s21_sub_two_positiv_numbers(value_1, value_2, &result2);
      else if (value_1_sign == 1 && value_2_sign == 0) {
        return_value = s21_add_two_positiv_numbers(value_1, value_2, &result2);
        sign = 1;
      } else if (value_1_sign == 1 && value_2_sign == 1) {
        return_value = s21_sub_two_positiv_numbers(value_1, value_2, &result2);
        sign = 1;
      } else if (value_1_sign == 0 && value_2_sign == 1)
        return_value = s21_add_two_positiv_numbers(value_1, value_2, &result2);
    } else {
      if (value_1_sign == 0 && value_2_sign == 0) {
        return_value = s21_sub_two_positiv_numbers(value_2, value_1, &result2);
        sign = 1;
      } else if (value_1_sign == 1 && value_2_sign == 0) {
        return_value = s21_add_two_positiv_numbers(value_1, value_2, &result2);
        sign = 1;
      } else if (value_1_sign == 0 && value_2_sign == 1)
        return_value = s21_add_two_positiv_numbers(value_1, value_2, &result2);
      else if (value_1_sign == 1 && value_2_sign == 1)
        return_value = s21_sub_two_positiv_numbers(value_2, value_1, &result2);
    }

    if (sign) {
      if (return_value == 1) return_value = 2;
      s21_set_bit_to_1_for_bits3(&(result2.bits[3]), 31);
    }
  }

  if (return_value == 0) {
    for (int i = 0; i < 4; ++i) result->bits[i] = result2.bits[i];
  }

  return return_value;
}