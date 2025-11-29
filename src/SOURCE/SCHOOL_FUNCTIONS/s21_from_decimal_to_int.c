#include "../../s21_decimal.h"

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int return_value = 0;
  if (dst == NULL) return_value = 1;
  if (s21_is_correct_decimal(src) == 0) return_value = 1;

  if (return_value == 0) {
    int sign = s21_get_bit_for_bits3(src.bits[3], 31);

    int l = s21_get_scaling_factor(src);
    // printf("l = %d\n", l);

    while (l > 0) {
      s21_Divide_by_ten_oPNWSWС(&src);
      --l;
    }

    if (src.bits[1] != 0 || src.bits[2] != 0)
      return_value = 1;
    else {
      *dst = src.bits[0];

      if (sign) *dst = *dst * (-1);
    }
  }

  return return_value;
}