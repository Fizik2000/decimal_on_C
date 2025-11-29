#include "../../s21_decimal.h"

int s21_get_decimal_sign(s21_decimal a) {
  return s21_get_bit_for_bits3(a.bits[3], 31);
}