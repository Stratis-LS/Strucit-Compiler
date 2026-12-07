/* TEST 09 - Acces aux champs de struct via ->
   Verifie : p->champ en lecture et en ecriture */

struct point {
  int x;
  int y;
};

int test(struct point *p) {
  int a;
  p->x = 10;
  p->y = 20;
  a = p->x;
  return a;
}
