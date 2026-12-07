/* ERREUR 11 - Caractere invalide isole (#)
   Avant correction : l'erreur lexicale etait ignoree et la compilation reussissait */

int main() {
    int a;
    a = 1; #
    return a;
}
