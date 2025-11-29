#include "../../s21_decimal.h"

int s21_add_two_positiv_numbers(s21_decimal value_1, s21_decimal value_2,
                                s21_decimal *result) {
  int return_value = 0;
  for (int i = 0; i < 4; ++i) result->bits[i] = 0;

  s21_decimal check_add = {{0, 0, 0, 0}};
  s21_decimal one = {{1, 0, 0, 0}};
  int last_digit_for_round = 0;
  s21_decimal decimal_with_min_scaling =
      s21_get_scaling_factor(value_1) > s21_get_scaling_factor(value_2)
          ? value_2
          : value_1;
  s21_decimal decimal_with_max_scaling =
      s21_get_scaling_factor(value_1) > s21_get_scaling_factor(value_2)
          ? value_1
          : value_2;
  int min_scaling = s21_get_scaling_factor(decimal_with_min_scaling);
  int max_scaling = s21_get_scaling_factor(decimal_with_max_scaling);

  check_add = decimal_with_min_scaling;
  check_add.bits[3] = 0;
  while (min_scaling < max_scaling &&
         s21_Multiply_by_ten_oPNWSWС(&check_add) == 0) {
    decimal_with_min_scaling = check_add;
    ++min_scaling;
  }

  check_add = decimal_with_max_scaling;
  check_add.bits[3] = 0;
  while (min_scaling < max_scaling) {
    s21_decimal qaws = s21_Divide_by_ten_oPNWSWС(&decimal_with_max_scaling);
    last_digit_for_round = qaws.bits[0];
    --max_scaling;
  }
  if (s21_AoPNWSWС(decimal_with_max_scaling, decimal_with_min_scaling,
                   &check_add) == 0)
    *result = check_add;
  else {
    last_digit_for_round = (s21_get_last_digit(decimal_with_max_scaling) +
                            s21_get_last_digit(decimal_with_min_scaling)) %
                           10;
    s21_Divide_by_ten_oPNWSWС(&decimal_with_max_scaling);
    s21_Divide_by_ten_oPNWSWС(&decimal_with_min_scaling);

    s21_AoPNWSWС(decimal_with_max_scaling, decimal_with_min_scaling, result);
    --max_scaling;
    --min_scaling;
  }

  if (min_scaling < 0 || max_scaling < 0) return_value = 1;
  if (last_digit_for_round == 5) {
    if ((s21_get_last_digit(*result)) % 2 == 0) {
    } else {
      if (s21_AoPNWSWС(*result, one, &check_add) == 0)
        *result = check_add;
      else
        return_value = 1;
    }
  } else if (last_digit_for_round > 5) {
    if (s21_AoPNWSWС(*result, one, &check_add) == 0)
      *result = check_add;
    else
      return_value = 1;
  }
  s21_set_scaling_factor(result, max_scaling);

  return return_value;
}