/* ERREUR 01 - Caractere lexical invalide (@)
   Attendu : "Caractere invalide: @. Ligne X" */

int foo() {
    int x;
    x = 5 @ 3;
    return x;
}
