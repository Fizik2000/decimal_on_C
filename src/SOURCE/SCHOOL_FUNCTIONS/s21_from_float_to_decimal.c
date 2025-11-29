#include "../../s21_decimal.h"

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int return_value = 0;
  int sign = sign = src < 0 ? 1 : 0;
  int round_number = 0;

  float *qawsz = &src;
  if (qawsz == NULL) return_value = 1;

  if (dst == NULL)
    return_value = 1;
  else {
    src = src > 0 ? src : src * (-1);
    if (src < 0.0000000000000000000000000001 && src != 0) {
      for (int i = 0; i < 4; ++i) dst->bits[i] = 0;
      return_value = 1;
    } else if (src > 79228162514264337593543950335.0)
      return_value = 1;
  }

  if (return_value == 0) {
    double src_double = (double)src;

    for (int i = 0; i < 4; ++i) dst->bits[i] = 0;
    s21_decimal ten = s21_str_to_decimal("10");
    int integer_part = 0;

    // calculate integer part

    for (long int a = (long int)src_double; a > 0; a = a / 10) ++integer_part;

    // calculate significant whole part
    int significant_digits_whole_part;
    if (integer_part > 7)
      significant_digits_whole_part = 7;
    else
      significant_digits_whole_part = integer_part;

    long int c = (long int)src_double;

    for (int q = integer_part; significant_digits_whole_part < q; --q) {
      if (significant_digits_whole_part == q - 1) round_number = c % 10;
      c = c / 10;
    }
    for (s21_decimal ten_degree = {{1, 0, 0, 0}}; c > 0;
         c = c / 10, s21_MoPNWSWС(ten_degree, ten, &ten_degree)) {
      s21_decimal b = {{c % 10, 0, 0, 0}};
      s21_MoPNWSWС(b, ten_degree, &b);
      s21_AoPNWSWС(*dst, b, dst);
    }
    if (integer_part > 7) {
      if (round_number > 4) {
        s21_decimal one = s21_str_to_decimal("1");
        s21_AoPNWSWС(*dst, one, dst);
      }
    }

    for (int q = significant_digits_whole_part; q < integer_part; ++q)
      s21_MoPNWSWС(*dst, ten, dst);

    int scal = 0;
    for (int printable_digits = integer_part;
         printable_digits < 7 && (long int)src_double != src_double;
         ++printable_digits) {
      src_double = src_double * 10;

      s21_decimal b = {{((long int)src_double) % 10, 0, 0, 0}};
      s21_MoPNWSWС(*dst, ten, dst);
      s21_AoPNWSWС(*dst, b, dst);
      ++scal;
    }
    round_number = ((long int)(src_double * 10)) % 10;
    if (integer_part <= 7) {
      if (round_number > 4) {
        s21_decimal one = s21_str_to_decimal("1");
        s21_AoPNWSWС(*dst, one, dst);
      }
    }

    s21_set_scaling_factor(dst, scal);
    if (sign) s21_set_bit_to_1_for_bits3(&(dst->bits[3]), 31);
  }

  return return_value;
}