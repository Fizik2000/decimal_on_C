#include "../../s21_decimal.h"

int s21_is_not_equal(s21_decimal a, s21_decimal b) {
  int return_value = s21_is_equal(a, b);
  if (return_value == 1)
    return_value = 0;
  else if (return_value == 0)
    return_value = 1;
  return return_value;
}