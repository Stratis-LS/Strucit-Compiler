/* TEST 11 - Conditions avec && et ||
   Verifie : and_cond, or_cond, les 6 operateurs de comparaison */

int test(int a, int b, int c) {
  int res;
  res = 0;
  if (a > 0 && b > 0) {
    res = 1;
  }
  if (a == 0 || b == 0) {
    res = 2;
  }
  if (a != b && b <= c) {
    res = 3;
  }
  if (a >= c || b < c) {
    res = 4;
  }
  return res;
}
