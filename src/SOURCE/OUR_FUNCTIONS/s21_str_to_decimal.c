#include "../../s21_decimal.h"

s21_decimal s21_str_to_decimal(char *str) {
  int scaling_factor = 0;
  int number_for_scaling_factor = 0;
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal ten = {{10, 0, 0}};
  int i = 0;
  if (str[0] == '-') ++i;

  for (; str[i]; ++i) {
    if (str[i] == ',' || str[i] == '.')
      number_for_scaling_factor = i;

    else {
      s21_decimal digit = {{str[i] - '0', 0, 0, 0}};
      s21_MoPNWSWС(a, ten, &a);
      s21_AoPNWSWС(a, digit, &a);
    }
  }
  if (number_for_scaling_factor == 0)
    scaling_factor = 0;
  else
    scaling_factor = i - number_for_scaling_factor - 1;

  s21_set_scaling_factor(&a, scaling_factor);
  if (str[0] == '-') a.bits[3] = a.bits[3] | 2147483648;
  return a;
}