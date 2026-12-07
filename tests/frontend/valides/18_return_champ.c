/* TEST 18 - return p->champ doit renvoyer la VALEUR du champ
   (bug corrige : renvoyait l'adresse du champ apres une affectation) */

struct liste {
    int valeur;
    struct liste *suivant;
};

extern void *malloc(int size);

struct liste *allouer(struct liste *p) {
    p->suivant = malloc(sizeof(struct liste));
    return p->suivant;
}

int main() {
    return 0;
}
