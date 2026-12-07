/* TEST 13 - Pointeurs de fonction
   Verifie : declaration d'un pointeur de fonction et appel &fonction */

struct liste {
  int val;
  struct liste *suivant;
};

extern void *malloc(int size);

struct liste *identite(struct liste *p) {
  return p;
}

struct liste *parcours(struct liste *l, struct liste *(*f)(struct liste *p)) {
  struct liste *p;
  p = f(l);
  return p;
}

int main() {
  struct liste *t;
  t = parcours(0, &identite);
  return 0;
}
