/* TEST 03 - Operations sur les pointeurs
   Verifie : & (adresse), * (dereferencement), arithmetique pointeur */

int test_pointeurs() {
    int x;
    void *p;
    void *q;
    int y;

    x = 5;
    p = &x;

    y = *p;

    p = p + 4;
    p = p - 4;

    *p = x;

    q = &x;
    p = q;

    return y;
}
