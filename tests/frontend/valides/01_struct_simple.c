/* TEST 01 - Declaration de struct simple
   Verifie : struct avec champ int et pointeur sur struct */

struct noeud {
  int valeur;
  struct noeud *suivant;
};

int main() {
  return 0;
}
