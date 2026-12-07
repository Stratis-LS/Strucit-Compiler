/* ERREUR 02 - Mot-cle interdit dans le backend : struct
   Le backend ne connait pas struct (supprime par le compilateur)
   Attendu : erreur syntaxique */

struct Noeud {
    int val;
};

int foo() {
    return 0;
}
