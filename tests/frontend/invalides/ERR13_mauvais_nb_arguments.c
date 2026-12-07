/* ERREUR 13 - Appel avec un mauvais nombre d'arguments */

extern int printd(int i);

int main() {
    printd(1, 2);
    return 0;
}
