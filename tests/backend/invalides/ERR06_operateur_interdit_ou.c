/* ERREUR 06 - Operateur || interdit dans le backend
   Attendu : erreur lexicale ou syntaxique */

int foo() {
    int a;
    int b;
    a = 0;
    b = 1;
    if (a > 0 || b > 0) goto Lok;
    return 0;
Lok:
    return 1;
}
