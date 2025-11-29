#include "../../s21_decimal.h"

int s21_get_bit_for_bits3(unsigned num, int index) {
  return ((num >> index) & 1);
}