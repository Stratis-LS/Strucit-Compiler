/* TEST 11 - Declarations de variables melangees avec les instructions
   Verifie : dans le backend, les declarations peuvent apparaitre
   n'importe ou dans un bloc (pattern typique du code genere) */

int test_melange() {
    int x;
    x = 1;
    int y;
    y = x + 1;
    void *p;
    p = 0;
    int z;
    z = x + y;
    void *q;
    q = p;
    return z;
}
