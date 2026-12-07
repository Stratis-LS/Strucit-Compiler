/* TEST 07 - Boucle while traduite en goto
   Pattern : goto Ltest ; Lwhile: corps ; Ltest: if cond goto Lwhile */

int puissance() {
    int base;
    int exp;
    int res;
    int _t1;

    base = 2;
    exp = 8;
    res = 1;

    goto Ltest2;

Lwhile2:
    _t1 = res * base;
    res = _t1;
    _t1 = exp - 1;
    exp = _t1;

Ltest2:
    if (exp > 0) goto Lwhile2;

    return res;
}
