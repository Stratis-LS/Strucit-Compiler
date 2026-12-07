/* ERREUR 06 - Mot-cle goto interdit dans le frontend
   Le frontend ne connait pas goto (reserve au backend)
   Attendu : erreur lexicale (goto non reconnu comme mot-cle valide)
   ou erreur syntaxique */

int foo() {
  int x;
  x = 0;
  goto Lfin;
Lfin:
  return x;
}
