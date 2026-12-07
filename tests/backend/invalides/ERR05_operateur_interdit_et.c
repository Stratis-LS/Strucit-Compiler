/* ERREUR 05 - Operateur && interdit dans le backend
   Le backend n'a pas && (doit etre decompose en plusieurs if..goto)
   Attendu : erreur lexicale sur '&' suivi de '&' ou erreur syntaxique */

int foo() {
    int a;
    int b;
    a = 1;
    b = 2;
    if (a > 0 && b > 0) goto Lok;
    return 0;
Lok:
    return 1;
}
