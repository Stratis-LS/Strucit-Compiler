/* TEST 10 - Operateur sizeof
   Verifie : sizeof sur struct*, int, void*, et variable */

extern void *malloc(int size);

struct noeud {
  int val;
  struct noeud *next;
};

void *allouer(struct noeud *p) {
  void *m;
  m = malloc(sizeof(p));
  return m;
}
