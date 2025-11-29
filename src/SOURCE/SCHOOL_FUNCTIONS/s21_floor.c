#include "../../s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  int return_value = 0;
  if (result == NULL)
    return_value = 1;
  else {
    for (int i = 0; i < 4; ++i) result->bits[i] = 0;
  }
  if (s21_is_correct_decimal(value) == 0) return_value = 1;

  if (return_value == 0) {
    unsigned l_flag = 0;
    for (int sc = s21_get_scaling_factor(value); sc > 0; --sc) {
      s21_decimal ll = {{0, 0, 0, 0}};
      ll = s21_Divide_by_ten_oPNWSWС(&value);
      if (ll.bits[0] != 0) l_flag = 1;
    }
    s21_decimal one = {{1, 0, 0, 0}};
    if (l_flag == 1) {
      if (s21_get_bit_for_bits3(value.bits[3], 31) == 1) {
        s21_AoPNWSWС(value, one, &value);
      }
    }
    value.bits[3] = value.bits[3] & 2147483648;
    *result = value;
  }

  return return_value;
}