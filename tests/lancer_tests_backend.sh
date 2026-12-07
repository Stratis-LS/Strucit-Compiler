#!/bin/bash
# ============================================================
# tests/lancer_tests_backend.sh
# Lance tous les tests du parseur STRUCIT-backend
#
# Usage (depuis la racine du projet) :
#   bash tests/lancer_tests_backend.sh ./strucit_be
#
# Usage (depuis tests/) :
#   bash lancer_tests_backend.sh ../strucit_be
# ============================================================

PARSEUR="${1:-./strucit_be}"
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
VALIDES="$SCRIPT_DIR/backend/valides"
INVALIDES="$SCRIPT_DIR/backend/invalides"

VERT="\033[32m"
ROUGE="\033[31m"
JAUNE="\033[33m"
RESET="\033[0m"

ok=0
fail=0

echo "============================================"
echo "  TESTS DU PARSEUR STRUCIT-BACKEND"
echo "  Parseur : $PARSEUR"
echo "============================================"

# --- Tests valides : le parseur DOIT accepter ---
echo ""
echo "--- FICHIERS VALIDES (doivent passer) ---"
for f in "$VALIDES"/*.c; do
    nom=$(basename "$f")
    sortie=$("$PARSEUR" "$f" 2>&1)
    rc=$?
    if [ $rc -eq 0 ]; then
        echo -e "  ${VERT}PASS${RESET}  $nom"
        ok=$((ok+1))
    else
        echo -e "  ${ROUGE}FAIL${RESET}  $nom"
        echo "         -> $sortie"
        fail=$((fail+1))
    fi
done

# --- Tests invalides : le parseur DOIT rejeter ---
echo ""
echo "--- FICHIERS INVALIDES (doivent echouer) ---"
for f in "$INVALIDES"/*.c; do
    nom=$(basename "$f")
    sortie=$("$PARSEUR" "$f" 2>&1)
    rc=$?
    if [ $rc -ne 0 ] && [ -n "$sortie" ]; then
        echo -e "  ${VERT}PASS${RESET}  $nom"
        echo -e "         ${JAUNE}-> $(echo "$sortie" | head -1)${RESET}"
        ok=$((ok+1))
    else
        echo -e "  ${ROUGE}FAIL${RESET}  $nom  (aurait du etre rejete)"
        fail=$((fail+1))
    fi
done

# --- Bilan ---
echo ""
echo "============================================"
echo -e "  Resultat : ${VERT}$ok passes${RESET}  /  ${ROUGE}$fail echecs${RESET}  /  $((ok+fail)) total"
echo "============================================"

[ $fail -eq 0 ] && exit 0 || exit 1
