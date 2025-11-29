#include "../../s21_decimal.h"

int s21_Multiply_by_ten_oPNWSWС(s21_decimal* result) {
  s21_decimal ten = {{10, 0, 0, 0}};
  return s21_MoPNWSWС(*result, ten, result);
}