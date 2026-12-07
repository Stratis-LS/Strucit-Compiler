/* ERREUR 03 - Parenthese non fermee dans un if
   Attendu : erreur syntaxique */

int foo() {
  int x;
  x = 1;
  if (x > 0 {
    return 1;
  }
  return 0;
}
