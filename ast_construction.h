
#ifndef __AST_CONSTRUCTION__
#define __AST_CONSTRUCTION__

#include "type_ast.h"

Ast creer_operation(TypeOperateur opr , Ast opde_gauche , Ast opde_droit) ;
// renvoie un arbre abstrait de nature OPERATEUR,  d'operateur opr 
// et ayant opde_gauche et opde_droit pour fils gauche et droit

Ast creer_valeur(int val) ; 
// renvoie un arbre abstrait "feuille", de nature OPERATION  
// et de valeur val
Ast creer_seqinst ( Ast opde_gauche , Ast opde_droit)  ;
Ast creer_idf (char v [])  ;
Ast creer_aff  ( Ast opde_gauche , Ast opde_droit) ;
Ast creer_lire ( Ast opde_gauche ) ;
Ast creer_ecrire ( Ast opde_gauche ) ;
Ast creer_si(Ast Acond, Ast Athen, Ast Aelse)  ;

Ast creer_egal(Ast gauche, Ast droite) ; 
Ast creer_diff(Ast gauche, Ast droite) ;
Ast creer_inf(Ast gauche, Ast droite) ;
Ast creer_infeg(Ast gauche, Ast droite) ;
Ast creer_sup(Ast gauche, Ast droite) ;
Ast creer_supeg(Ast gauche, Ast droite) ;

Ast creer_et(Ast gauche, Ast droite);
Ast creer_ou(Ast gauche, Ast droite);
Ast creer_non(Ast expr) ; 
Ast creer_tantque(Ast Acond, Ast Abody) ;
Ast creer_pour(Ast ag, Ast ad, Ast mil, Ast abody) ;
#endif
