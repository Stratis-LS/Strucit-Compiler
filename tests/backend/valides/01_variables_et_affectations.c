/* TEST 01 - Variables et affectations simples
   Verifie : declarations int et void*, copies, constantes */

int test_variables() {
    int x;
    int y;
    void *p;
    void *q;

    x = 0;
    y = 42;
    x = y;
    p = 0;
    q = p;

    return x;
}
