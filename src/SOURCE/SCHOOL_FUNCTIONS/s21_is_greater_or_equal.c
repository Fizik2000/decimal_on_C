#include "../../s21_decimal.h"

int s21_is_greater_or_equal(s21_decimal a, s21_decimal b) {
  int return_value = 1;
  if (s21_is_equal(a, b) == 1)
    return_value = 1;
  else
    return_value = s21_is_greater(a, b);
  return return_value;
}