/* TEST 05 - Structures if et if-else
   Verifie : if simple, if-else, conditions composees */

int valeur_absolue(int x) {
  int res;
  if (x >= 0) {
    res = x;
  } else {
    res = -x;
  }
  return res;
}

int max(int a, int b) {
  if (a > b)
    return a;
  return b;
}
