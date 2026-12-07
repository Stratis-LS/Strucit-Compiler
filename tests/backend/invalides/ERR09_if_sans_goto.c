/* ERREUR 09 - if sans goto (syntaxe frontend interdite dans le backend)
   Dans le backend, if est TOUJOURS suivi de goto
   Attendu : erreur syntaxique */

int foo() {
    int x;
    x = 5;
    if (x > 0) {
        x = 1;
    }
    return x;
}
