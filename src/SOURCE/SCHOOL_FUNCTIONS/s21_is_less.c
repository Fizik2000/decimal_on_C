#include "../../s21_decimal.h"

int s21_is_less(s21_decimal a, s21_decimal b) {
  int return_value = 1;
  if (s21_is_correct_decimal(a) == 0)
    return_value = 2;
  else if (s21_is_correct_decimal(b) == 0)
    return_value = 2;
  if (return_value != 2) {
    int is_both_null = 1;
    int equal_flag = s21_is_equal(a, b);
    for (int i = 0; i < 3; ++i)
      if (a.bits[i] != 0 || b.bits[i] != 0) is_both_null = 0;
    if (s21_get_decimal_sign(a) < s21_get_decimal_sign(b))
      return_value = 0;
    else if (s21_get_decimal_sign(a) > s21_get_decimal_sign(b)) {
    } else {
      s21_decimal ten = {{10, 0, 0, 0}};
      int scaling_a = s21_get_scaling_factor(a),
          scaling_b = s21_get_scaling_factor(b);
      int min = scaling_a < scaling_b ? scaling_a : scaling_b;
      int max = scaling_a > scaling_b ? scaling_a : scaling_b;

      max = max - min;
      min = 0;

      s21_decimal dec_min = scaling_a < scaling_b ? a : b;
      while (max > 0 && s21_MoPNWSWС(dec_min, ten, &dec_min) == 0) {
        if (scaling_a < scaling_b)
          a = dec_min;
        else
          b = dec_min;
        --max;
      }
      // print_decimal_binary(a); printf(" "); print_binary(a.bits[3]);
      // printf("\n"); print_decimal_binary(b); printf(" ");
      // print_binary(b.bits[3]); printf("\n"); printf("max = %d || min = %d\n",
      // max, min);
      if (max == min) {
        for (int i = 2; i >= 0; --i) {
          if (a.bits[i] < b.bits[i])
            i = -1;
          else if (a.bits[i] > b.bits[i]) {
            i = -1;
            return_value = 0;
          }
        }
      } else if (scaling_a < scaling_b)
        return_value = 0;
    }
    // printf("return_value = %d\n", return_value);
    if (equal_flag == 1)
      return_value = 0;

    else if (s21_get_decimal_sign(a) == 1 && s21_get_decimal_sign(b) == 1) {
      if (return_value == 1)
        return_value = 0;
      else
        return_value = 1;
    }
    if (is_both_null == 1) return_value = 0;
  }
  return return_value;
}