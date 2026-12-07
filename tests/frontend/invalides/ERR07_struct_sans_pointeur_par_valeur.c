/* ERREUR 07 - Passage d'une struct par valeur (interdit dans STRUCIT)
   Les structs ne peuvent etre passees que par pointeur
   Attendu : erreur syntaxique (pas de regle struct IDENT dans param) */

struct point {
  int x;
  int y;
};

int test(struct point p) {
  return p.x;
}
