#include "../../s21_decimal.h"

int s21_get_last_digit(s21_decimal a) {
  return ((a.bits[2] % 10 * 6) % 10 + (a.bits[1] % 10 * 6) % 10 +
          (a.bits[0]) % 10) %
         10;
}