#include "../../s21_decimal.h"

int s21_rounding(s21_decimal* a) {
  int sign_flag = s21_get_bit_for_bits3(a->bits[3], 31);
  int scaling_factor = s21_get_scaling_factor(*a);
  a->bits[3] = 0;
  s21_decimal q = {{0, 0, 0, 0}};
  while (scaling_factor != 0) {
    q = s21_Divide_by_ten_oPNWSWС(a);
    --scaling_factor;
  }
  if (sign_flag) s21_set_bit_to_1_for_bits3(&(a->bits[3]), 31);
  return q.bits[0];
}