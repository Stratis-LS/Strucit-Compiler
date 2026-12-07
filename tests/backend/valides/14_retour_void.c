/* TEST 14 - Fonctions void (return sans valeur)
   Verifie : return; dans une fonction void */

extern void free(void *ptr);

void liberer(void *p) {
    free(p);
    return;
}

void ne_fait_rien() {
    return;
}

int main() {
    ne_fait_rien();
    return 0;
}
