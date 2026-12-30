
#ifndef __ANALYSE_SYNTAXIQUE__
#define __ANALYSE_SYNTAXIQUE__

#include "analyse_lexicale.h"
#include "type_ast.h"

void analyser (char * nomFichier, Ast * A);

int calculer (int x, int y, Nature_Lexeme op);

void Rec_facteur(Ast * A);
void Rec_terme(Ast * A);
void Rec_eag(Ast * A);
void Rec_seq_terme(Ast * A);
void Rec_seq_facteur(Ast * A);
void Rec_suite_seq_terme(Ast Ag, Ast * A);
void Rec_suite_seq_facteur(Ast Ag, Ast * A);
void Rec_op1 (TypeOperateur * Op);
void Rec_op2 (TypeOperateur * Op);
void rec_seq_aff ();
void rec_aff ();
void Rec_inst(Ast *A) ;
void Rec_suite_seq_inst (Ast A1, Ast* A ) ;
void Rec_seq_inst ( Ast * A) ;
void Rec_pgm(Ast *A) ;
void interpreter_ecrire(Ast* A)  ;
void interpreter_lire(Ast* A) ;
void interpreter_aff(Ast *A)  ;
void interpreter(Ast * A ) ;
int est_op_CMP(Lexeme lex) ;
int est_op_logique(Lexeme lex) ;
void Rec_condition(Ast *a)  ;
int valeur_booleenne(Ast A) ;
void interpreter_si_alors_sinon(Ast A) ;
void interpreter_tantque(Ast A) ;
void interpreter_pour_variantde_vers(Ast A) ;
#endif
