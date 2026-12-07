/* TEST 08 - Pointeurs : & (adresse) et * (dereferencement)
   Verifie : &x  *p  arithmetique sur pointeurs */

extern void *malloc(int size);

int test() {
  int x;
  int *p;
  int val;

  x = 42;
  p = &x;
  val = *p;
  p = p + 1;
  p = p - 1;
  *p = 10;

  return val;
}
