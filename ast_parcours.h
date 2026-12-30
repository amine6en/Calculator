#ifndef __AST_PARCOURS__
#define __AST_PARCOURS__

void afficher_ast(Ast expr) ;
// affiche l'arbre abstrait de l'expression arithmetique expr
void aff_bool(TypeBool op) ;
int evaluation(Ast expr) ;
// calcule la valeur de l'expression arithmetique expr
// FONCTION A COMPLETER !

void aff_comparaison(TypeComparaison comparaison ,Ast expr) ;
void aff_operateur(TypeOperateur operateur) ;
#endif

