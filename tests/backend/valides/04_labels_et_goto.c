/* TEST 04 - Labels et branchements goto
   Verifie : LABEL_DEF (etiquette:), goto inconditionnel */

int test_goto() {
    int x;

    x = 0;
    goto Lfin;

Lmort:
    x = 99;

Lfin:
    return x;
}
