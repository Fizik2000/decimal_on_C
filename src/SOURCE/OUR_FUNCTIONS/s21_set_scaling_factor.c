#include "../../s21_decimal.h"

void s21_set_scaling_factor(s21_decimal* a, int scaling_factor) {
  for (int i = 16, k = 0; i < 23; ++i, ++k) {
    if (s21_get_bit_for_bits3(scaling_factor, k) == 1)
      s21_set_bit_to_1_for_bits3(&(a->bits[3]), i);
  }
}
