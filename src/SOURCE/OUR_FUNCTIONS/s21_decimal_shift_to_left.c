#include "../../s21_decimal.h"

void s21_decimal_shift_to_left(s21_decimal* p_num, int index) {
  for (int i = 0; i < index; ++i) {
    (*p_num).bits[2] = (*p_num).bits[2] << 1;
    if (s21_get_bit(*p_num, 32) == 1) s21_set_bit_to_1(p_num, 31);
    (*p_num).bits[1] = (*p_num).bits[1] << 1;
    if (s21_get_bit(*p_num, 64) == 1) s21_set_bit_to_1(p_num, 63);
    (*p_num).bits[0] = (*p_num).bits[0] << 1;
  }
}