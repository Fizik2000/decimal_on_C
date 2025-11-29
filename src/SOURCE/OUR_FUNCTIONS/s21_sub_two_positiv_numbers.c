#include "../../s21_decimal.h"

int s21_sub_two_positiv_numbers(s21_decimal value_1, s21_decimal value_2,
                                s21_decimal *result) {
  int is_max_scaling_bigger_flag = 0;
  int is_digit_after_comma = 0;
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
  if (s21_is_greater(decimal_with_max_scaling, decimal_with_min_scaling))
    is_max_scaling_bigger_flag = 1;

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
    if (last_digit_for_round != 0 && is_max_scaling_bigger_flag == 0)
      is_digit_after_comma = 1;
    --max_scaling;
  }

  if (is_max_scaling_bigger_flag == 0)
    last_digit_for_round = (10 - last_digit_for_round) % 10 - 1;

  if (is_max_scaling_bigger_flag)
    s21_DoPNWSWС(decimal_with_max_scaling, decimal_with_min_scaling, result);
  else
    s21_DoPNWSWС(decimal_with_min_scaling, decimal_with_max_scaling, result);

  if (is_digit_after_comma) s21_DoPNWSWС(*result, one, result);

  if (last_digit_for_round == 5) {
    if ((s21_get_last_digit(*result)) % 2 == 0) {
    } else
      s21_AoPNWSWС(*result, one, result);
  } else if (last_digit_for_round > 5)
    s21_AoPNWSWС(*result, one, result);

  s21_set_scaling_factor(result, max_scaling);

  return 0;
}