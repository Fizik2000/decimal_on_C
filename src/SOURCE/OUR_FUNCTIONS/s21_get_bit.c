#include "../../s21_decimal.h"

int s21_get_bit(s21_decimal num, int index) {
  int b = 2;
  while (index > 31) {
    --b;
    index -= 32;
  }
  return ((num.bits[b] >> (31 - index)) & 1);
}