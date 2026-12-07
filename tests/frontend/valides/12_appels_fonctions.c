/* TEST 12 - Appels de fonctions avec differents types d'arguments
   Verifie : appel avec int, void*, struct*, retour de fonction */

extern void *malloc(int size);
extern void free(void *ptr);

struct cell {
  int data;
  struct cell *next;
};

struct cell *creer(int val) {
  struct cell *p;
  p = malloc(sizeof(p));
  p->data = val;
  p->next = 0;
  return p;
}

void detruire(struct cell *p) {
  free(p);
  return;
}

int lire(struct cell *p) {
  return p->data;
}

int main() {
  struct cell *c;
  int v;
  c = creer(42);
  v = lire(c);
  detruire(c);
  return v;
}
