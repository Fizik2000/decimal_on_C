#include "../../s21_decimal.h"

int s21_is_correct_decimal(s21_decimal a) {
  int return_value = 1;
  for (int i = 0; i < 16; ++i) {
    if (s21_get_bit_for_bits3(a.bits[3], i) == 1) return_value = 0;
  }
  for (int i = 24; i < 31; ++i) {
    if (s21_get_bit_for_bits3(a.bits[3], i) == 1) return_value = 0;
  }
  if (s21_get_scaling_factor(a) > 28) return_value = 0;
  return return_value;
}