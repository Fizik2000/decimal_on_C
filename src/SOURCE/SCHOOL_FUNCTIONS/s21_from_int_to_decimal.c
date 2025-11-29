#include "../../s21_decimal.h"

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  int return_value = 0;

  if (dst == NULL) return_value = 1;

  if (return_value == 0) {
    int compare = src;
    for (int i = 0; i < 4; ++i) dst->bits[i] = 0;

    if (src < 0) {
      s21_set_bit_to_1_for_bits3(&(*dst).bits[3], 31);
      src = src * (-1);
    }

    dst->bits[0] = src;
    return_value = compare == src ? 0 : 1;
  }
  return return_value;
}