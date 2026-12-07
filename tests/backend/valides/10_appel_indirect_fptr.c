/* TEST 10 - Appel indirect via pointeur de fonction
   Verifie : (*f)(args)  pattern typique genere par le compilateur
   pour les appels de fonctions passees en parametre */

extern void *malloc(int size);

void *appliquer(void *f, void *x) {
    void *res;

    res = (*f)(x);

    return res;
}

void *doubler(void *p) {
    int val;
    int _t1;

    val = *p;
    _t1 = val * 2;
    *p = _t1;

    return p;
}

int main() {
    void *p;
    void *f;
    void *res;

    p = malloc(4);
    *p = 21;

    f = &doubler;
    res = appliquer(f, p);

    return 0;
}
