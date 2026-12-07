/* ERREUR 11 - Caractere invalide isole (#)
   Avant correction : l'erreur lexicale n'etait pas bloquante */

int foo() {
    int x;
    x = 1; #
    return x;
}
