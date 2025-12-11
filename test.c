#include <stdio.h>

static double random_double(unsigned i);

int main() {
  unsigned total = 10000000;
  unsigned unique = 0;
  for (unsigned i = 0; i < total; ++i) {
    double a = random_double(i);
    double b = random_double(i + 1);
    double c = a + b;
    if (c != a && c != b)
      ++unique;
  }
  printf("Unique: %.02f%%\n", (double) unique / total * 100);
}





static unsigned noise(unsigned i, unsigned s);

double random_double(unsigned i) {
  unsigned x[2];
  x[0] = noise(i, 0);
  x[1] = noise(i, 1);
  double y;
  __builtin_memcpy(&y, &x, 8);
  return y;
}






unsigned noise(unsigned i, unsigned s) {
  // Algorithm: SquirrelNoise5
  // http://eiserloh.net/noise/SquirrelNoise5.hpp
	i *= 0xd2a80a3f;
	i += s;
	i ^= (i >> 9);
	i += 0xa884f197;
	i ^= (i >> 11);
	i *= 0x6C736F4B;
	i ^= (i >> 13);
	i += 0xB79F3ABB;
	i ^= (i >> 15);
	i *= 0x1b56c4f5;
	i ^= (i >> 17);
	return i;
}
