
#ifndef __TYPE_AST__
#define __TYPE_AST__ 

typedef enum {OPERATION, VALEUR,N_SEPINST,N_IDF,N_AFF,N_LIRE,N_ECRIRE,N_SI,N_CMP,N_BOOL,N_TANQUE, N_POUR, N_DE_VERS} TypeAst ;
typedef enum {N_PLUS, N_MUL, N_MOINS, N_DIV} TypeOperateur ;
typedef enum {N_EG, N_SUP, N_SUPEG, N_INF, N_INFEG, N_DIFF} TypeComparaison ;
typedef enum {N_NON, N_ET, N_OU} TypeBool ;
typedef struct noeud { 
	TypeAst nature ;
	TypeOperateur operateur ;
	TypeComparaison  Comparaison ;
	TypeBool Op_bool ;
	struct noeud *gauche, *droite ,*milieu;
	int valeur ;
	char idf[250] ;
} NoeudAst ;

typedef NoeudAst *Ast ;

#endif  
