/* ERREUR 04 - Mot-cle interdit : for
   Attendu : erreur syntaxique */

int foo() {
    int i;
    int s;
    s = 0;
    for (i = 0; i < 10; i = i + 1) {
        s = s + i;
    }
    return s;
}
