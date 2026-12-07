/* TEST 05 - Branchements conditionnels if..goto
   Verifie : les 6 operateurs de comparaison dans if (cond) goto L
   Rappel : pas de && ni || dans le backend, pas de else */

int test_conditions() {
    int a;
    int b;
    int res;

    a = 5;
    b = 10;
    res = 0;

    if (a == b) goto Lega;
    if (a != b) goto Ldif;
    if (a < b) goto Linf;
    if (a > b) goto Lsup;
    if (a <= b) goto Linfega;
    if (a >= b) goto Lsupega;

Lega:
    res = 1;
    goto Lfin;

Ldif:
    res = 2;
    goto Lfin;

Linf:
    res = 3;
    goto Lfin;

Lsup:
    res = 4;
    goto Lfin;

Linfega:
    res = 5;
    goto Lfin;

Lsupega:
    res = 6;

Lfin:
    return res;
}
