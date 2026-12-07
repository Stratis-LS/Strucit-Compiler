/* ERREUR 07 - Operateur -> interdit dans le backend
   (Il n'y a plus de struct donc -> n'a pas de sens)
   Attendu : erreur lexicale sur '->' */

int foo() {
    void *p;
    int x;
    x = p->val;
    return x;
}
