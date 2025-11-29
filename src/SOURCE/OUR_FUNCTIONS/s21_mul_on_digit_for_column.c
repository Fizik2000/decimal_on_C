#include "../../s21_decimal.h"

int s21_mul_on_digit_for_column(s21_decimal value_1, int a, int number_mul,
                                int number_divide, s21_decimal* result,
                                int* last_sum) {
  int return_value = 0;
  s21_decimal d = {{a, 0, 0, 0}};
  int i = number_mul - number_divide;
  if (i == 0) {
    return_value = s21_MoPNWSWС(value_1, d, result);
    *last_sum += (s21_get_last_digit(value_1) * a) % 10;
  }

  else if (i < 0) {
    int y = (s21_get_last_digit(value_1) * a) / 10;  // Ok
    s21_decimal yy = {{0, 0, 0, 0}};
    yy.bits[0] = y;
    s21_Divide_by_ten_oPNWSWС(&value_1);
    s21_MoPNWSWС(value_1, d, result);
    s21_AoPNWSWС(*result, yy, result);
    for (int l = i + 1; l < 0; ++l) s21_Divide_by_ten_oPNWSWС(result);

    *last_sum += (s21_get_last_digit(*result)) % 10;
  }

  else if (i > 0) {
    for (int l = i; l > 0;) {
      return_value = s21_Multiply_by_ten_oPNWSWС(&value_1);
      --l;
      if (return_value == 1) i = 0;
    }
    if (return_value) {
    } else
      return_value = s21_MoPNWSWС(value_1, d, result);
  }
  return return_value;
}