#include "../../s21_decimal.h"

void s21_set_bit_to_opposite(s21_decimal* p_num, int index) {
  int b = 2;
  while (index > 31) {
    --b;
    index -= 32;
  }
  int two_degree = 1;
  two_degree = two_degree << (31 - index);
  (*p_num).bits[b] = (*p_num).bits[b] ^ two_degree;
}