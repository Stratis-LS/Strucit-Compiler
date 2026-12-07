/* TEST 02 - Operations arithmetiques (code trois adresses)
   Verifie : +  -  *  /  avec exactement un operateur par affectation */

int test_arithmetique() {
    int a;
    int b;
    int c;
    int d;

    a = 10;
    b = 3;

    c = a + b;
    c = a - b;
    c = a * b;
    c = a / b;

    d = -a;

    return d;
}
