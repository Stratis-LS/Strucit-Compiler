/* ERREUR 01 - Caractere lexical invalide (@)
   Attendu : erreur lexicale */

int foo() {
  int x;
  x = 5 @ 3;
  return x;
}
