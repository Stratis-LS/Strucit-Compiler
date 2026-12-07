/* TEST 17 - sizeof(struct X) et identifiants commencant par _ */

struct noeud {
    int valeur;
    struct noeud *suivant;
};

extern void *malloc(int size);

struct noeud *nouveau() {
    struct noeud *_n;
    _n = malloc(sizeof(struct noeud));
    return _n;
}

int main() {
    nouveau();
    return 0;
}
