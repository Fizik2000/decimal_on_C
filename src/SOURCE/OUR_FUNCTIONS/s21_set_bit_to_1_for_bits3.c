#include "../../s21_decimal.h"

void s21_set_bit_to_1_for_bits3(unsigned int* p_num, int index) {
  *p_num = (int)(*p_num);
  int two_degree = 1;
  two_degree = two_degree << index;
  *p_num = *p_num | two_degree;
}