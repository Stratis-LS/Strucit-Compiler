/* ERREUR 08 - goto sans nom de label
   Attendu : erreur syntaxique */

int foo() {
    int x;
    x = 0;
    goto ;
    return x;
}
