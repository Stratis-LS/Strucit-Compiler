/* TEST 06 - Boucle for traduite en goto (pattern typique du compilateur)
   Verifie : la traduction standard d'un for en code trois adresses
   Pattern : init ; goto Ltest ; Lfor: corps ; increment ; Ltest: if cond goto Lfor */

int somme() {
    int i;
    int s;
    int _t1;

    i = 0;
    s = 0;

    goto Ltest1;

Lfor1:
    _t1 = s + i;
    s = _t1;
    _t1 = i + 1;
    i = _t1;

Ltest1:
    if (i < 10) goto Lfor1;

    return s;
}
