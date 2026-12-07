/* ERREUR 10 - Instruction return sans point-virgule
   Attendu : erreur syntaxique */

int foo() {
  int x;
  x = 42;
  return x
}
