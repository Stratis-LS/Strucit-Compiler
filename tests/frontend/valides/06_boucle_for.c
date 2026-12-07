/* TEST 06 - Boucle for
   Verifie : for avec init, condition, increment */

int somme(int n) {
  int i;
  int s;
  s = 0;
  for (i = 0; i < n; i = i + 1) {
    s = s + i;
  }
  return s;
}
