/* ERREUR 03 - Mot-cle interdit : while
   Le backend n'a pas while (traduit en goto par le compilateur)
   Attendu : erreur syntaxique */

int foo() {
    int i;
    i = 0;
    while (i < 10) {
        i = i + 1;
    }
    return i;
}
