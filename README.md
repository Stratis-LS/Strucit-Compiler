# Strucit : compilateur d'un sous-langage du C

**Auteurs :** Lucas Scotto, Jérémy Lépreux

Compilateur pour un sous-langage du C, en deux parties (Flex / Bison / C) :

- **Frontend** (`strucit_fe`) : traduit un programme Strucit (structs, `for`, `while`,
  `if/else`, `&&`, `||`, pointeurs, pointeurs de fonction…) vers un code « backend »
  à base de `goto`, de labels et de variables temporaires.
- **Backend** (`strucit_be`) : analyseur syntaxique qui vérifie que le code généré
  respecte la grammaire du langage cible.

## Prérequis

`gcc`, `make`, `flex`, `bison` (sous Ubuntu/Debian : `sudo apt install build-essential flex bison`).

## Utilisation

```bash
make                                   # compile strucit_fe et strucit_be
./strucit_fe programme.c sortie.c      # frontend -> code backend (sans 2e argument : sur stdout)
./strucit_be sortie.c                  # verifie le code genere
```

Les deux outils renvoient le code de retour **0** en cas de succès et **1** en cas d'erreur
(lexicale, syntaxique ou sémantique). En cas d'erreur, le frontend ne laisse pas de fichier de sortie.

## Commandes `make`

| Commande | Rôle |
|---|---|
| `make` | compile le frontend et le backend |
| `make strucit_fe` / `make strucit_be` | compile une seule partie |
| `make test` | lance **tous** les tests (72) |
| `make test-frontend` | 32 tests frontend (18 valides, 14 invalides) |
| `make test-backend` | 27 tests backend (15 valides, 12 invalides) |
| `make test-default` | 13 tests fournis par le professeur (frontend puis vérification backend) |
| `make clean` | supprime exécutables, fichiers Flex/Bison et `tests/default/generated` |

Un test **valide** réussit si le programme renvoie 0 ; un test **invalide** réussit si le
programme renvoie un code différent de 0 avec un message d'erreur.

## Vérifications effectuées par le frontend

- erreurs lexicales (caractère inconnu, commentaire non fermé) : **bloquantes** ;
- erreurs de syntaxe ;
- identifiants non déclarés, doubles déclarations (variables, structs, champs) ;
- nombre d'arguments d'un appel de fonction déclarée ;
- un appel à une fonction jamais déclarée (ex. `malloc`) est accepté avec un avertissement
  (déclaration implicite, comme en C89) ;
- `sizeof(int)`, `sizeof(x)`, `sizeof(struct X *)` (4 octets) et `sizeof(struct X)` (taille de la struct).

## Limites connues

- Pas de vérification de types complète (affectation int ↔ pointeur, types des arguments…).
- Les tests du backend vérifient la **syntaxe** du code généré, pas son exécution.
