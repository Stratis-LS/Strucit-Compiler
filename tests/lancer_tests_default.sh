#!/bin/bash
# ============================================================
# tests/lancer_tests_default.sh
#
#Pour chaque fichier frontend dans tests/default/ :
#   1. Le compiler avec strucit  -> genere un fichier _3.c
#   2. Verifier le _3.c avec strucit_be
#
# Usage (depuis la racine du projet) :
#   bash tests/lancer_tests_default.sh ./strucit_fe ./strucit_be
# ============================================================

COMPIL="${1:-./strucit_fe}"
PARSEUR="${2:-./strucit_be}"
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
DEFAULT_DIR="$SCRIPT_DIR/default"
GEN_DIR="$SCRIPT_DIR/default/generated"

VERT="\033[32m"
ROUGE="\033[31m"
JAUNE="\033[33m"
RESET="\033[0m"

ok=0
fail=0

# Creer le dossier de sortie pour les fichiers generes
mkdir -p "$GEN_DIR"

echo "============================================"
echo "  TESTS PAR DEFAUT (fichiers du professeur)"
echo "  Compilateur : $COMPIL"
echo "  Parseur BE  : $PARSEUR"
echo "  Generes dans: $GEN_DIR"
echo "============================================"
echo ""

for src in "$DEFAULT_DIR"/*.c; do
    base=$(basename "$src" .c)
    gen="$GEN_DIR/${base}_3.c"
    nom="$base"

    # --- Etape 1 : compilation frontend -> backend (code retour 0) ---
    fe_err=$("$COMPIL" "$src" "$gen" 2>&1 >/dev/null)
    if [ $? -ne 0 ]; then
        echo -e "  ${ROUGE}FAIL${RESET}  $nom"
        echo -e "         ${JAUNE}[FE] $(echo "$fe_err" | head -1)${RESET}"
        fail=$((fail+1))
        continue
    fi

    # --- Etape 2 : verification parseur backend (code retour 0) ---
    be_out=$("$PARSEUR" "$gen" 2>&1)

    if [ $? -eq 0 ]; then
        echo -e "  ${VERT}PASS${RESET}  $nom"
        echo -e "         ${JAUNE}-> ${base}_3.c genere et valide${RESET}"
        ok=$((ok+1))
    else
        echo -e "  ${ROUGE}FAIL${RESET}  $nom"
        echo -e "         [FE] OK  |  ${JAUNE}[BE] $(echo "$be_out" | head -1)${RESET}"
        fail=$((fail+1))
    fi
done

echo ""
echo "============================================"
echo -e "  Resultat : ${VERT}$ok passes${RESET}  /  ${ROUGE}$fail echecs${RESET}  /  $((ok+fail)) total"
echo "============================================"

[ $fail -eq 0 ] && exit 0 || exit 1
