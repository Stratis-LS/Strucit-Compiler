/* ERREUR 02 - Utilisation d'un mot-cle reserve comme identifiant
   Attendu : erreur syntaxique */

int foo() {
  int while;
  while = 5;
  return while;
}
