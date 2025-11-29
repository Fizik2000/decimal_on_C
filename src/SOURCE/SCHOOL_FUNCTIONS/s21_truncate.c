#include "../../s21_decimal.h"

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int return_value = 0;
  if (result == NULL)
    return_value = 1;
  else {
    for (int i = 0; i < 4; ++i) result->bits[i] = 0;
  }
  if (s21_is_correct_decimal(value) == 0) return_value = 1;

  if (return_value == 0) {
    for (int i = 0; i < 4; ++i) result->bits[i] = 0;
    s21_rounding(&value);
    *result = value;
    result->bits[3] = result->bits[3] & 2147483648;
  }

  return return_value;
}