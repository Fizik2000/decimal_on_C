#include "../../s21_decimal.h"

int s21_get_scaling_factor(s21_decimal a) {
  int scaling_factor = 0;
  int y = 1;
  for (int k = 16; k < 23; ++k) {
    if (s21_get_bit_for_bits3(a.bits[3], k) == 1)
      scaling_factor = scaling_factor | y;
    y = y << 1;
  }
  return scaling_factor;
}