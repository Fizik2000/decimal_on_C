#include "../../s21_decimal.h"

int s21_round(s21_decimal value, s21_decimal *result) {
  int return_value = 0;
  if (result == NULL)
    return_value = 1;
  else {
    for (int i = 0; i < 4; ++i) result->bits[i] = 0;
  }
  if (s21_is_correct_decimal(value) == 0) return_value = 1;

  if (return_value == 0) {
    for (int i = 0; i < 4; ++i) result->bits[i] = 0;
    int l = 0;
    l = s21_rounding(&value);
    s21_decimal one = {{1, 0, 0, 0}};
    if (l > 4) s21_AoPNWSWС(value, one, &value);
    value.bits[3] = value.bits[3] & 2147483648;
    *result = value;
  }

  return return_value;
}