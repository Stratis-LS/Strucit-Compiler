#!/bin/bash
# ============================================================
# tests/lancer_tests_frontend.sh
# Lance tous les tests du compilateur STRUCIT-frontend
#
# Usage (depuis la racine du projet) :
#   bash tests/lancer_tests_frontend.sh ./strucit_fe
# ============================================================

COMPIL="${1:-./strucit_fe}"
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
VALIDES="$SCRIPT_DIR/frontend/valides"
INVALIDES="$SCRIPT_DIR/frontend/invalides"

VERT="\033[32m"
ROUGE="\033[31m"
JAUNE="\033[33m"
RESET="\033[0m"

ok=0
fail=0

echo "============================================"
echo "  TESTS DU COMPILATEUR STRUCIT-FRONTEND"
echo "  Compilateur : $COMPIL"
echo "============================================"

# --- Tests valides : le compilateur DOIT accepter ---
echo ""
echo "--- FICHIERS VALIDES (doivent compiler) ---"
for f in "$VALIDES"/*.c; do
    nom=$(basename "$f")
    # Critere : code de retour 0 (le message sur stderr n'est qu'informatif)
    stderr_out=$("$COMPIL" "$f" 2>&1 >/dev/null)
    rc=$?
    if [ $rc -eq 0 ]; then
        echo -e "  ${VERT}PASS${RESET}  $nom"
        ok=$((ok+1))
    else
        echo -e "  ${ROUGE}FAIL${RESET}  $nom"
        echo "         -> $(echo "$stderr_out" | head -1)"
        fail=$((fail+1))
    fi
done

# --- Tests invalides : le compilateur DOIT rejeter ---
echo ""
echo "--- FICHIERS INVALIDES (doivent echouer) ---"
for f in "$INVALIDES"/*.c; do
    nom=$(basename "$f")
    # Critere : code de retour != 0 ET un message d'erreur est affiche
    stderr_out=$("$COMPIL" "$f" 2>&1 >/dev/null)
    rc=$?
    if [ $rc -ne 0 ] && [ -n "$stderr_out" ]; then
        echo -e "  ${VERT}PASS${RESET}  $nom"
        echo -e "         ${JAUNE}-> $(echo "$stderr_out" | head -1)${RESET}"
        ok=$((ok+1))
    else
        echo -e "  ${ROUGE}FAIL${RESET}  $nom  (aurait du echouer)"
        fail=$((fail+1))
    fi
done

# --- Bilan ---
echo ""
echo "============================================"
echo -e "  Resultat : ${VERT}$ok passes${RESET}  /  ${ROUGE}$fail echecs${RESET}  /  $((ok+fail)) total"
echo "============================================"

[ $fail -eq 0 ] && exit 0 || exit 1
