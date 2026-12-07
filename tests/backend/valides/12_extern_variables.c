/* TEST 12 - Declarations extern variees
   Verifie : extern pour fonctions (int, void, void*) et variables */

extern int printf(void *fmt);
extern void exit(int code);
extern void *malloc(int size);
extern void free(void *ptr);
extern int errno;
extern void *stdin;

int main() {
    int e;

    e = errno;

    if (e == 0) goto Lok;
    exit(1);

Lok:
    return 0;
}
