/* TEST 08 - if-else traduit en goto
   Verifie : la traduction d'un if-else (pas de else dans le backend)
   Pattern : if (!cond) goto Lelse ; then ; goto Lfin ; Lelse: else ; Lfin: */

int valeur_absolue() {
    int x;
    int res;

    x = -5;

    if (x >= 0) goto Lthen3;
    res = -x;
    goto Lfin3;

Lthen3:
    res = x;

Lfin3:
    return res;
}
