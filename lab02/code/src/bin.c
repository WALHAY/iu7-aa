#include "bin.h"

bool is2pow(unsigned long long value) {
  if (value == 0)
    return false;
  return (value & (value - 1)) == 0;
}

bool is2pow_rec(unsigned long long value) {
  if (value == 0)
    return false;
  if (value % 2 != 0)
    return value == 1;

  return is2pow_rec(value / 2);
}
