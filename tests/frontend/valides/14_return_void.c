/* TEST 14 - Fonction void et return sans valeur
   Verifie : void func(...) et return; */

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
