/* ERREUR 09 - for avec condition manquante (point-virgule manquant)
   Attendu : erreur syntaxique */

int foo() {
  int i;
  for (i = 0 i < 10; i = i + 1) {
    i = i + 1;
  }
  return i;
}
