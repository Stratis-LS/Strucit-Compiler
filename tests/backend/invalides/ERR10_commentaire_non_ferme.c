/* ERREUR 10 - Commentaire non ferme apres du code valide
   Attendu : "Erreur lexicale : commentaire non ferme" */

int foo() {
    return 0;
}

/* Ce commentaire n'est jamais ferme...
   le parseur doit detecter l'EOF inattendu
