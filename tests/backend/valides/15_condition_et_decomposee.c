/* TEST 15 - Condition "et" (&&) decomposee en plusieurs if..goto
   Dans le frontend on ecrit : if (a > 0 && b > 0)
   Dans le backend, il faut decomposer car && est interdit */

int test_et_logique() {
    int a;
    int b;
    int res;

    a = 3;
    b = 5;
    res = 0;

    /* Equivalent de : if (a > 0 && b > 0) res = 1; */
    if (a <= 0) goto Lfaux4;
    if (b <= 0) goto Lfaux4;
    res = 1;
    goto Lfin4;

Lfaux4:
    res = 0;

Lfin4:
    return res;
}
