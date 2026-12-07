/* TEST 07 - Boucle while
   Verifie : while avec condition */

int puissance(int base, int exp) {
  int res;
  res = 1;
  while (exp > 0) {
    res = res * base;
    exp = exp - 1;
  }
  return res;
}
