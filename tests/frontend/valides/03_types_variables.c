/* TEST 03 - Tous les types de variables locales
   Verifie : int, void*, int*, struct* */

struct point {
  int x;
  int y;
};

int test() {
  int a;
  void *p;
  int *q;
  struct point *r;
  a = 0;
  return a;
}
