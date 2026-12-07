/* TEST 09 - Appels de fonctions et extern
   Verifie : extern, appels avec arguments int et void*, retour void* */

extern void *malloc(int size);
extern void free(void *ptr);
extern int printd(int n);

void *allouer_entier(int val) {
    void *p;
    void *_t1;

    p = malloc(4);
    *p = val;

    return p;
}

int lire_entier(void *p) {
    int res;

    res = *p;

    return res;
}

int main() {
    void *p;
    int x;
    int _t1;

    p = allouer_entier(42);
    x = lire_entier(p);
    free(p);

    _t1 = printd(x);

    return 0;
}
