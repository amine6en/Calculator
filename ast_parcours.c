
#include <stdio.h>
#include <stdlib.h>
#include "type_ast.h"
#include "ast_parcours.h"
#include "table_symbole.h"

// void aff_operateur(TypeOperateur op){
// 	switch (op) {
// 		case N_PLUS:
// 			printf("+ \n") ;
// 			break;
// 		case N_MOINS:
// 			printf("-") ;
// 			break;
// 		case N_MUL:
// 			printf("*") ;
// 			break;
// 		case N_DIV:
// 			printf("/");
// 			break;
// 	} 
// }


// void affic (Ast expr)
// {
// 	afficher_ast( expr) ;
// 	printf("\n");
// }

// void afficher_ast(Ast expr) 

// {
// 	if( expr == NULL ) 
// 	{
// 			return  ;
// 	}
			
// 	switch (expr->nature) {
//         case OPERATION:
//                         aff_operateur(expr->operateur) ;
//                         afficher_ast(expr->gauche);
//                         printf("  ,  ");
//                         afficher_ast(expr->droite);
//                         printf(")");
// 		break ;
//         case VALEUR:
//                   	printf("%d", expr->valeur);
// 		break ;
// 		case N_AFF :
// 						printf(GRN"%s "RESET,expr->idf) ;
// 						printf(YEL"("RESET);
//                         afficher_ast(expr->gauche);
//                         printf(" , ");
//                         afficher_ast(expr->droite);
//                         printf(YEL")"RESET);
// 		break;
// 		case N_ECRIRE :
// 						printf(GRN"%s  "RESET,expr->idf) ;
// 						printf("%s ",expr->idf) ;
// 						printf(CYN"("RESET);
//                         afficher_ast(expr->gauche);
//                         printf(CYN")"RESET);
// 		break;
// 		case N_LIRE :
// 						printf(GRN"%s  "RESET,expr->idf) ;
// 						printf(MAG"("RESET);
//                         afficher_ast(expr->gauche);
//                         printf(MAG")"RESET);
// 		break;
// 		case N_SEPINST :
// 						printf(GRN"%s "RESET,expr->idf) ;
// 						printf(RED" ( "RESET);
//                         afficher_ast(expr->gauche);
//                         printf(" , ");
//                         afficher_ast(expr->droite);
//                         printf(RED" ) "RESET);
// 		break ;
// 		case N_IDF :

// 						printf(WHT"("RESET);
//                         printf("%s ",expr->idf);
//                         printf(WHT")"RESET);
// 		break;
// 	default:
// 					printf("ERREUR : AST NATURE ==> c %d <==33\n",expr->nature);
// 					exit (1) ;
// 			break;
// 	}
	
// }

int evaluation(Ast expr) {
		
	int fg, fd;
	int v;
	switch (expr->nature) {

		case VALEUR:
			return expr->valeur;
		case N_IDF : 
				if (estPresentTS( expr->idf, & v ) )
						return v ;
		case OPERATION:
			fg = evaluation(expr->gauche);
			fd = evaluation(expr->droite);

			switch (expr->operateur) 
			{

				case N_PLUS:
					return fg + fd;
				case N_MUL:
					return fg * fd;
				case N_MOINS:
					return fg - fd;
				case N_DIV:
					return fg / fd;
				default:
					printf("ERREUR: Opérateur inconnu\n");
					exit(1);
			}

		default:
			printf("ERREUR : AST NATURE\n");
			break;
		
	}

	return -1 ;
}


void aff_comparaison(TypeComparaison comparaison ,Ast expr) {
    switch (comparaison) {
        case N_EG:
        case N_SUP:
        case N_SUPEG:
        case N_INF:
        case N_INFEG:
        case N_DIFF:
				printf(GRN "%s " RESET, expr->idf);
				break;

        default:
            printf("ERREUR : type de comparaison non reconnu\n");
            exit(1);
    }
}


void afficher_ast(Ast expr) {
    if (expr == NULL) {
        printf ("aaaa") ;
        return;
    }

    switch (expr->nature) {
        case OPERATION:
            aff_operateur(expr->operateur);
            printf("(");
            afficher_ast(expr->gauche);
            printf(",");
            afficher_ast(expr->droite);
            printf(")");
            break;
        case VALEUR:
            printf("%d", expr->valeur);
            break;
        case N_AFF:
            printf(GRN "%s " RESET, expr->idf);
            printf(YEL "(" RESET);
            afficher_ast(expr->gauche);
            printf(",");
            afficher_ast(expr->droite);
            printf(YEL ")" RESET);
            break;
        case N_ECRIRE:
            printf(GRN "%s " RESET, expr->idf);
            printf(CYN "(" RESET);
            afficher_ast(expr->gauche);
            printf(CYN ")" RESET);
            break;
        case N_LIRE:
            printf(GRN "%s " RESET, expr->idf);
            printf(MAG "(" RESET);
            afficher_ast(expr->gauche);
            printf(MAG ")" RESET);
            break;
        case N_SEPINST:
            printf(GRN "%s " RESET, expr->idf);
            printf(RED " (" RESET);
            afficher_ast(expr->gauche);
            printf(",");
            afficher_ast(expr->droite);
            printf(RED " ) " RESET);
            break;
        case N_IDF:
            printf(WHT "(" RESET);
            printf("%s ", expr->idf);
            printf(WHT ")" RESET);
            break;
        case N_CMP:
            aff_comparaison(expr->Comparaison,expr);
            printf("(");
            afficher_ast(expr->gauche);
            printf(",");
            afficher_ast(expr->droite);
            printf(")");
            break;
        case N_BOOL:
            aff_bool(expr->Op_bool);
            printf("(");
            afficher_ast(expr->gauche);
            printf(",");
            afficher_ast(expr->droite);
            printf(")");
            break;
        case N_SI:
            printf(GRN "%s " RESET, expr->idf);
            printf("(");
            afficher_ast(expr->gauche);
            printf(")");
            printf(GRN " N_ALORS " RESET);
            printf("(");
            afficher_ast(expr->milieu);
            printf(")");
            printf(GRN " N_SINON " RESET);
            printf("(");
            afficher_ast(expr->droite);
            printf(")");
            break;
        case N_TANQUE:
            printf(GRN "N_TANQUE(" RESET);
            afficher_ast(expr->gauche);
            printf(",");
            afficher_ast(expr->droite);
            printf(")");
            break;
        case N_POUR:
            printf(GRN "N_POUR(" RESET);
            afficher_ast(expr->gauche);
            printf(",");
            afficher_ast(expr->droite->gauche);
            printf(",");
            afficher_ast(expr->droite->droite);
            printf(",");
            afficher_ast(expr->milieu);
            printf(")");
            break;
        case N_DE_VERS:
            printf(GRN "N_DE_VERS(" RESET);
            afficher_ast(expr->gauche);
            printf(",");
            afficher_ast(expr->droite);
            printf(")");
            break;
        default:
            printf("ERREUR : AST NATURE ==> c %d <==\n", expr->nature);
            exit(1);
            break;
    }
}


void aff_operateur(TypeOperateur operateur) {
	switch (operateur) {
	case N_PLUS:
		printf(BLUBOLD "+ " RESET);
		break;
	case N_MOINS:
		printf(BLUBOLD "- " RESET);
		break;
	case N_MUL:
		printf(BLUBOLD "* " RESET);
		break;
	case N_DIV:
		printf(BLUBOLD "/ " RESET);
		break;
	default:
		printf("ERREUR : OPERATEUR INCONNU\n");
		exit(1);
		break;
	}
}

void aff_bool(TypeBool op) {
	switch(op) {
		case N_NON:
			printf(GRN" N_NON"RESET);
			break;
		case N_ET:
			printf(GRN"N_ET"RESET);
			break;
		case N_OU:
			printf(GRN"N_OU"RESET);
			break;
		default:
			printf("ERREUR : OPÉRATEUR BOOLÉEN INCONNU\n");
			exit(1);
	}
}

