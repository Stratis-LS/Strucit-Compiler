/* TEST 13 - Programme complet : liste chainee
   Reproduction fidele du fichier exemple du prof, verifie l'ensemble
   des constructions du langage backend dans un contexte realiste */

extern void *malloc(int size);
extern void free(void *ptr);

void *allouer(void *p) {
    void *_t1;
    void *_t2;

    if (p == 0) goto Lelse1;

    _t1 = p + 4;
    _t2 = malloc(4);
    *_t1 = _t2;
    return _t1;

Lelse1:
    p = malloc(8);
    return p;
}

void *desallouer(void *p) {
    void *q;
    void *_t1;

    _t1 = p + 4;
    q = *_t1;
    free(p);
    return q;
}

void *parcours(void *l, void *f) {
    int i;
    void *p;
    void *tete;

    p = (*f)(l);
    tete = p;
    i = 0;

    goto Ltest1;

Lfor1:
    p = (*f)(p);
    int _t1;
    _t1 = i + 1;
    i = _t1;

Ltest1:
    if (i < 100) goto Lfor1;

    return tete;
}

int main() {
    void *tete;
    void *_t1;
    void *_t2;

    _t1 = &allouer;
    _t2 = &desallouer;
    tete = parcours(0, _t1);
    parcours(tete, _t2);

    return 1;
}
