CC      = gcc
CFLAGS  = -Wall -Wextra -g

# Repertoires
FE      = frontend
BE      = backend
DE      = tests/default
TESTS   = tests

# Executables produits a la racine du projet
FRONTEND = strucit_fe
BACKEND  = strucit_be

# ============================================================
# Cible par defaut : compile les deux
# ============================================================
all: $(FRONTEND) $(BACKEND)


# ============================================================
# FRONTEND : strucit
# Sources : frontend/structfe.y  frontend/frontend(ANSI-C).l
#           frontend/ast.c  frontend/symtable.c  frontend/codegen.c
# ============================================================

$(FE)/structfe.tab.c $(FE)/structfe.tab.h: $(FE)/structfe.y
	bison -d $(FE)/structfe.y -o $(FE)/structfe.tab.c

$(FE)/lex.yy.c: $(FE)/frontend(ANSI-C).l $(FE)/structfe.tab.h
	flex -o $(FE)/lex.yy.c "$(FE)/frontend(ANSI-C).l"

$(FRONTEND): $(FE)/structfe.tab.c $(FE)/lex.yy.c \
             $(FE)/ast.c $(FE)/symtable.c $(FE)/codegen.c \
             $(FE)/ast.h $(FE)/symtable.h $(FE)/codegen.h
	$(CC) $(CFLAGS) -o $(FRONTEND) \
		$(FE)/structfe.tab.c \
		$(FE)/lex.yy.c \
		$(FE)/ast.c \
		$(FE)/symtable.c \
		$(FE)/codegen.c


# ============================================================
# BACKEND : strucit_be
# Sources : backend/structbe.y  backend/backend(ANSI-C).l
# ============================================================

$(BE)/structbe.tab.c $(BE)/structbe.tab.h: $(BE)/structbe.y
	bison -d $(BE)/structbe.y -o $(BE)/structbe.tab.c

$(BE)/lex_be.yy.c: $(BE)/backend(ANSI-C).l $(BE)/structbe.tab.h
	flex -o $(BE)/lex_be.yy.c "$(BE)/backend(ANSI-C).l"

$(BACKEND): $(BE)/structbe.tab.c $(BE)/lex_be.yy.c
	$(CC) $(CFLAGS) -o $(BACKEND) \
		$(BE)/structbe.tab.c \
		$(BE)/lex_be.yy.c


# ============================================================
# TESTS
# ============================================================

# Tests du frontend (valides + invalides)
test-frontend: $(FRONTEND)
	@bash $(TESTS)/lancer_tests_frontend.sh ./$(FRONTEND)

# Tests du backend (valides + invalides)
test-backend: $(BACKEND)
	@bash $(TESTS)/lancer_tests_backend.sh ./$(BACKEND)

# Tests du professeur : compile chaque .c frontend et verifie le backend genere
test-default: $(FRONTEND) $(BACKEND)
	@bash $(TESTS)/lancer_tests_default.sh ./$(FRONTEND) ./$(BACKEND)

# Lancer tous les tests
test: test-frontend test-backend test-default


# ============================================================
# NETTOYAGE
# ============================================================
clean:
	rm -f $(FRONTEND) $(BACKEND)
	rm -f $(FE)/structfe.tab.c $(FE)/structfe.tab.h $(FE)/lex.yy.c
	rm -f $(BE)/structbe.tab.c $(BE)/structbe.tab.h $(BE)/lex_be.yy.c
	rm -rf $(DE)/generated
	rm -f *.o $(FE)/*.o $(BE)/*.o

.PHONY: all test test-frontend test-backend test-default clean
