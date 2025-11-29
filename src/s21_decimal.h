#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <math.h>
#include <stdio.h>

typedef struct {
  unsigned int bits[4];
} s21_decimal;

// our functions
// s21_AoPNWSWС - addition of positive numbers without taking into account the
// sign and the fractional part s21_MoPNWSWС - multiply of positive numbers
// without taking into account the sign and the fractional part s21_DoPNWSWС -
// deducation of positive numbers without taking into account the sign and the
// fractional part s21_DivideoPNWSWС - deducation of positive numbers without
// taking into account the sign and the fractional part

int s21_add_two_positiv_numbers(s21_decimal value_1, s21_decimal value_2,
                                s21_decimal *result);
int s21_AoPNWSWС(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_column_mul(s21_decimal value_1, s21_decimal value_2,
                   s21_decimal *result, int *scaling);
void s21_decimal_shift_to_left(s21_decimal *p_num, int index);
void s21_decimal_shift_to_right(s21_decimal *p_num, int index);
s21_decimal s21_Divide_by_division(s21_decimal value_1, s21_decimal value_2,
                                   s21_decimal *result);
s21_decimal s21_Divide_by_ten_oPNWSWС(s21_decimal *result);
s21_decimal s21_DivideoPNWSWС(s21_decimal value_1, s21_decimal value_2,
                              s21_decimal *result);
int s21_DoPNWSWС(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_get_bit_for_bits3(unsigned int num, int index);
int s21_get_bit(s21_decimal num, int index);
int s21_get_decimal_sign(s21_decimal a);
int s21_get_last_digit(s21_decimal a);
int s21_get_scaling_factor(s21_decimal a);
int s21_is_correct_decimal(s21_decimal a);
int s21_MoPNWSWС(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul_on_digit_for_column(s21_decimal value_1, int a, int number_mul,
                                int number_divide, s21_decimal *result,
                                int *last_sum);
int s21_Multiply_by_ten_oPNWSWС(s21_decimal *result);
int s21_rounding(s21_decimal *a);
void s21_set_bit_to_1_for_bits3(unsigned int *p_num, int index);
void s21_set_bit_to_1(s21_decimal *p_num, int index);
void s21_set_bit_to_opposite(s21_decimal *p_num, int index);
void s21_set_scaling_factor(s21_decimal *a, int scaling_factor);
s21_decimal s21_str_to_decimal(char *str);
int s21_sub_two_positiv_numbers(s21_decimal value_1, s21_decimal value_2,
                                s21_decimal *result);

// school functions
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_floor(s21_decimal value, s21_decimal *result);
int s21_from_decimal_to_float(s21_decimal src, float *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_is_equal(s21_decimal a, s21_decimal b);
int s21_is_greater_or_equal(s21_decimal a, s21_decimal b);
int s21_is_greater(s21_decimal a, s21_decimal b);
int s21_is_less(s21_decimal a, s21_decimal b);
int s21_is_less_or_equal(s21_decimal a, s21_decimal b);
int s21_is_not_equal(s21_decimal a, s21_decimal b);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);

#endif