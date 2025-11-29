#include "../../s21_decimal.h"

// int s21_from_decimal_to_float(s21_decimal src, float *dst) {
//   *dst = 0;
//   int return_value = 0;
//   s21_decimal ten = {{10, 0, 0, 0}};
//   s21_decimal nol = {{0, 0, 0, 0}};
//   s21_decimal src_integer_part = src;

//   for (int scal = s21_get_scaling_factor(src); scal > 0; --scal) {
//     s21_Divide_by_ten_oPNWSWС(&src_integer_part);
//   }

//   int depth = 0;
//   for (s21_decimal er = src_integer_part; s21_is_not_equal(er, nol);
//        s21_Divide_by_ten_oPNWSWС(&er))
//     ++depth;
//   for (int d = depth - 1; d >= 0; --d) {
//     s21_decimal sed = src_integer_part;
//     for (int i = 0; i < d; ++i) s21_Divide_by_ten_oPNWSWС(&sed);
//     *dst = *dst * 10 + s21_get_last_digit(sed);
//   }

//   s21_decimal src_fractional_part;
//   for (int scal = s21_get_scaling_factor(src); scal > 0; --scal)
//     s21_MoPNWSWС(src_integer_part, ten, &src_integer_part);
//   s21_DoPNWSWС(src, src_integer_part, &src_fractional_part);
//   int depth_fractional = 0;
//   for (s21_decimal er = src_fractional_part; s21_is_not_equal(er, nol);
//        s21_Divide_by_ten_oPNWSWС(&er))
//     ++depth_fractional;

//   float f = 10.0;
//   for (int d = s21_get_scaling_factor(src) - 1; d >= 0; --d, f = f * 10) {
//     if (d > depth_fractional) {
//     } else {
//       s21_decimal sed = src_fractional_part;
//       for (int i = 0; i < d; ++i) s21_Divide_by_ten_oPNWSWС(&sed);
//       *dst = *dst + s21_get_last_digit(sed) / f;
//     }
//   }

//   if (s21_get_bit_for_bits3(src.bits[3], 31)) *dst = *dst * (-1);

//   return return_value;
// }

// int s21_from_decimal_to_float(s21_decimal src, float *dst) {
//   int return_value = 0;
//   if (dst == NULL) return_value = 1;
//   else *dst = 0;

//  if (s21_is_correct_decimal(src) == 0) return_value = 1;

//   if (return_value == 0) {
//     s21_decimal ten = {{10, 0, 0, 0}};
//   s21_decimal nol = {{0, 0, 0, 0}};
//   double dst_double = 0;

//   int depth = 0;
//   for (s21_decimal er = src; s21_is_not_equal(er, nol);
//        s21_Divide_by_ten_oPNWSWС(&er)) ++depth;

//   s21_decimal src_integer_part = src;

//   for (int scal = s21_get_scaling_factor(src); scal > 0; --scal) {
//     s21_Divide_by_ten_oPNWSWС(&src_integer_part);
//   }

//   for (int d = depth - 1; d >= 0; --d) {
//     s21_decimal sed = src_integer_part;
//     for (int i = 0; i < d; ++i) s21_Divide_by_ten_oPNWSWС(&sed);
//     dst_double = dst_double * 10 + s21_get_last_digit(sed);
//   }

//   s21_decimal src_fractional_part = {{0,0,0,0}};
//   for (int scal = s21_get_scaling_factor(src); scal > 0; --scal)
//     s21_MoPNWSWС(src_integer_part, ten, &src_integer_part);
//   s21_DoPNWSWС(src, src_integer_part, &src_fractional_part);
//   int depth_fractional = 0;
//   for (s21_decimal er = src_fractional_part; s21_is_not_equal(er, nol);
//        s21_Divide_by_ten_oPNWSWС(&er))
//     ++depth_fractional;

//   float f = 10.0;
//   for (int d = s21_get_scaling_factor(src) - 1; d >= 0; --d, f = f * 10) {
//     if (d > depth_fractional) {
//     } else {
//       s21_decimal sed = src_fractional_part;
//       for (int i = 0; i < d; ++i) s21_Divide_by_ten_oPNWSWС(&sed);
//       dst_double = dst_double + s21_get_last_digit(sed) / f;
//     }
//   }

//   if (s21_get_bit_for_bits3(src.bits[3], 31)) dst_double = dst_double * (-1);
//   *dst = (float)dst_double;
//   }

//   return return_value;
// }

#include "../../s21_decimal.h"

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int return_value = 0;
  if (dst == NULL)
    return_value = 1;
  else
    *dst = 0;

  if (s21_is_correct_decimal(src) == 0) return_value = 1;

  if (return_value == 0) {
    s21_decimal ten = {{10, 0, 0, 0}};
    s21_decimal nol = {{0, 0, 0, 0}};
    s21_decimal tyu = s21_str_to_decimal("10000000");
    double dst_double = 0;

    int depth = 0;
    for (s21_decimal er = src; s21_is_not_equal(er, nol);
         s21_Divide_by_ten_oPNWSWС(&er))
      ++depth;

    depth = depth - s21_get_scaling_factor(src);

    while (s21_is_less_or_equal(tyu, src)) s21_Divide_by_ten_oPNWSWС(&src);
    s21_decimal src_integer_part = src;

    for (int scal = s21_get_scaling_factor(src); scal > 0; --scal) {
      s21_Divide_by_ten_oPNWSWС(&src_integer_part);
    }

    for (int d = depth - 1; d >= 0; --d) {
      s21_decimal sed = src_integer_part;
      for (int i = 0; i < d; ++i) s21_Divide_by_ten_oPNWSWС(&sed);
      dst_double = dst_double * 10 + s21_get_last_digit(sed);
    }

    s21_decimal src_fractional_part = {{0, 0, 0, 0}};
    for (int scal = s21_get_scaling_factor(src); scal > 0; --scal)
      s21_MoPNWSWС(src_integer_part, ten, &src_integer_part);
    s21_DoPNWSWС(src, src_integer_part, &src_fractional_part);
    int depth_fractional = 0;
    for (s21_decimal er = src_fractional_part; s21_is_not_equal(er, nol);
         s21_Divide_by_ten_oPNWSWС(&er))
      ++depth_fractional;

    float f = 10.0;
    for (int d = s21_get_scaling_factor(src) - 1, r = 0;
         d >= 0 && r < 7 - depth; --d, f = f * 10, ++r) {
      if (d > depth_fractional) {
      } else {
        s21_decimal sed = src_fractional_part;
        for (int i = 0; i < d; ++i) s21_Divide_by_ten_oPNWSWС(&sed);
        dst_double = dst_double + s21_get_last_digit(sed) / f;
      }
    }

    for (int y = 7; y < depth; ++y) dst_double = (dst_double) * 10;

    if (s21_get_bit_for_bits3(src.bits[3], 31)) dst_double = dst_double * (-1);
    *dst = (float)dst_double;
  }

  return return_value;
}