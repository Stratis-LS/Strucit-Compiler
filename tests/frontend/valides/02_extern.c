/* TEST 02 - Declarations extern variees
   Verifie : extern pour fonctions int, void, void*, struct* et variables */

extern void *malloc(int size);
extern void free(void *ptr);
extern int printf(void *fmt);
extern int errno;

int main() {
  return 0;
}
