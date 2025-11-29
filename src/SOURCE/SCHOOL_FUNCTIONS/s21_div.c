#include "../../s21_decimal.h"

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_decimal result2 = {{0, 0, 0, 0}};
  int return_value = 0;

  if (s21_is_correct_decimal(value_1) == 0)
    return_value = 4;
  else if (s21_is_correct_decimal(value_2) == 0)
    return_value = 4;
  else if (result == NULL)
    return_value = 4;

  if (return_value == 0) {
    s21_decimal nul = {{0, 0, 0, 0}};

    int value_1_sign = s21_get_bit_for_bits3(value_1.bits[3], 31);
    int value_2_sign = s21_get_bit_for_bits3(value_2.bits[3], 31);
    int scaling =
        s21_get_scaling_factor(value_1) - s21_get_scaling_factor(value_2);
    value_1.bits[3] = 0;
    value_2.bits[3] = 0;

    s21_decimal remainder = {{0, 0, 0, 0}};
    if (s21_is_not_equal(value_2, nul))
      remainder = s21_DivideoPNWSWС(value_1, value_2, &result2);
    else
      return_value = 3;

    s21_decimal check = result2;
    int last_digit = 0;
    int r = 0;
    if (return_value != 0) {
    } else
      while (r == 0) {
        s21_decimal to_add = {{0, 0, 0, 0}};
        s21_decimal check_remaider = remainder;
        if (s21_Multiply_by_ten_oPNWSWС(&check_remaider) == 0) {
          remainder = check_remaider;
          remainder = s21_DivideoPNWSWС(remainder, value_2, &to_add);
        } else
          remainder = s21_Divide_by_division(remainder, value_2, &to_add);

        last_digit = to_add.bits[0];
        r = s21_Multiply_by_ten_oPNWSWС(&check);
        if (scaling > 27) {
          r = 1;
        }
        if (r == 0) {
          r = s21_AoPNWSWС(check, to_add, &check);
        }

        if (r == 0) {
          result2 = check;
          ++scaling;
        }
      }
    // rounding
    if (last_digit < 10) {
      int l = 0, rk = 0;
      s21_decimal one = {{1, 0, 0, 0}};
      s21_decimal check = result2;
      if (last_digit > 5) {
        l = s21_AoPNWSWС(check, one, &check);
        rk = 1;
      } else if (last_digit == 5 && (s21_get_last_digit(result2)) % 2 == 1) {
        l = s21_AoPNWSWС(check, one, &check);
        rk = 1;
      }
      if (l == 0) {
        if (rk == 1) s21_AoPNWSWС(result2, one, &result2);
      } else {
        last_digit = s21_get_last_digit(result2);
        s21_Divide_by_ten_oPNWSWС(&result2);
        --scaling;
        if (last_digit == 5 && (s21_get_last_digit(result2)) % 2 == 1)
          s21_AoPNWSWС(result2, one, &result2);
      }
    }

    while (s21_get_last_digit(result2) == 0 && scaling > 0) {
      s21_Divide_by_ten_oPNWSWС(&result2);
      --scaling;
    }

    if (scaling < 0 && return_value != 3) {
      if (value_1_sign == value_2_sign)
        return_value = 1;
      else
        return_value = 2;

    } else if (return_value == 0) {
      s21_set_scaling_factor(&result2, scaling);
      if (value_1_sign != value_2_sign)
        s21_set_bit_to_1_for_bits3(&(result2.bits[3]), 31);
    }
  }

  if (return_value == 0) {
    for (int i = 0; i < 4; ++i) result->bits[i] = result2.bits[i];
  }

  return return_value;
}