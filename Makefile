
all: calculette test_lexeme essai_ast interpreteur

# ====================== Fichiers executables ======================

calculette: analyse_lexicale.o analyse_syntaxique.o  lecture_caracteres.o  calculette.o ast_construction.o ast_parcours.o table_symbole.o
	gcc -g -Wall -o calculette analyse_lexicale.o analyse_syntaxique.o lecture_caracteres.o  calculette.o ast_construction.o ast_parcours.o table_symbole.o


interpreteur: analyse_lexicale.o analyse_syntaxique.o  lecture_caracteres.o  interpreteur.o ast_construction.o ast_parcours.o table_symbole.o
	gcc -g -Wall -o interpreteur analyse_lexicale.o analyse_syntaxique.o lecture_caracteres.o  interpreteur.o ast_construction.o ast_parcours.o table_symbole.o


test_lexeme: analyse_lexicale.o  lecture_caracteres.o  test_lexeme.o table_symbole.o
	gcc -g -Wall -o test_lexeme analyse_lexicale.o  lecture_caracteres.o  test_lexeme.o table_symbole.o

essai_ast: ast_construction.o  ast_parcours.o  essai_ast.o table_symbole.o
	gcc -g -Wall -o essai_ast ast_construction.o table_symbole.o  ast_parcours.o  essai_ast\
.o

# ====================== Fichiers objets ======================

analyse_lexicale.o: analyse_lexicale.c analyse_lexicale.h lecture_caracteres.h
	gcc -g -Wall -c analyse_lexicale.c

analyse_syntaxique.o: analyse_syntaxique.c analyse_syntaxique.h analyse_lexicale.h lecture_caracteres.h ast_construction.h ast_parcours.h type_ast.h  table_symbole.h
	gcc -g -Wall -c analyse_syntaxique.c

lecture_caracteres.o: lecture_caracteres.h lecture_caracteres.c
	gcc -g -Wall -c lecture_caracteres.c

table_symbole.o : table_symbole.c table_symbole.h
	gcc -g -Wall -c	 table_symbole.c


test_lexeme.o: analyse_lexicale.h test_lexeme.c
	gcc -g -Wall -c test_lexeme.c

ast_construction.o: ast_construction.c type_ast.h table_symbole.h
	gcc -g -Wall -c ast_construction.c

ast_parcours.o: ast_parcours.c type_ast.h table_symbole.h
	gcc -g -Wall -c ast_parcours.c

essai_ast.o: essai_ast.c  ast_construction.h  ast_parcours.h  type_ast.h table_symbole.h
	gcc -g -Wall -c essai_ast.c

calculette.o: ast_parcours.h analyse_lexicale.h calculette.c
	gcc -g -Wall -c calculette.c
interpreteur.o: ast_parcours.h analyse_lexicale.h interpreteur.c
	gcc -g -Wall -c interpreteur.c
clean:
	rm -f  test_lexeme calculette *.o essai_ast interpreteur





