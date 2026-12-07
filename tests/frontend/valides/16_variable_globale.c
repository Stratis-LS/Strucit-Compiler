/* TEST 16 - Variable globale utilisee dans une fonction
   (bug corrige : la globale etait "non declaree") */

int compteur;

int incr() {
    compteur = compteur + 1;
    return compteur;
}

int main() {
    compteur = 0;
    incr();
    return compteur;
}
