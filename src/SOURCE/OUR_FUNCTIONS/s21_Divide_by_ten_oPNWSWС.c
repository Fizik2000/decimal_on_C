#include "../../s21_decimal.h"

s21_decimal s21_Divide_by_ten_oPNWSWС(s21_decimal* result) {
  s21_decimal ten = {{10, 0, 0, 0}};
  return s21_DivideoPNWSWС(*result, ten, result);
}