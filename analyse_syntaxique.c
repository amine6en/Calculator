
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "analyse_syntaxique.h"
#include "analyse_lexicale.h"
#include "lecture_caracteres.h"
#include "type_ast.h"
#include "ast_construction.h"
#include "ast_parcours.h"
#include "table_symbole.h"



void analyser (char * nomFichier, Ast * A) 
{

	demarrer(nomFichier);
	// interpreter(A )  ;
	Rec_seq_inst (A) ;
	initTS();
	afficher_ast (*A) ;
	printf("\n");
	interpreter (A);

	afficheTS () ;
	// if (lexeme_courant().nature == FIN_SEQUENCE) {
	// 	printf("Syntaxe Correct\n");
	// } else {
	// 	printf("Erreur de syntaxe (analyser())\n");
	// 	exit(1);
	// }

	arreter();

}


// * ====================================================== *
void Rec_eag(Ast * A) {
	
	Rec_seq_terme(A);

}
// * ====================================================== *



// * ====================================================== *
void Rec_seq_terme(Ast * A) {
	Ast A1;
	Rec_terme(&A1);
	Rec_suite_seq_terme(A1, A);
}
// * ====================================================== *



// * ====================================================== *
void Rec_terme (Ast * A) 
{
	Rec_seq_facteur(A);
}
// * ====================================================== *



// * ====================================================== *
void Rec_suite_seq_terme(Ast Ag, Ast * A) 
{
	Ast Ad, A1;
	TypeOperateur Op;
	switch (lexeme_courant().nature) {

		case PLUS:
		case MOINS:
			Rec_op1(&Op);
			Rec_terme(&Ad);
			A1 = creer_operation(Op, Ag, Ad);
			Rec_suite_seq_terme(A1, A);
			break;
		default:
			*A = Ag;
			break; // epsilon
	}
}
// * ====================================================== *



// * ====================================================== *
void Rec_seq_facteur(Ast * A) 
{
	Ast A1;
	Rec_facteur(&A1);
	Rec_suite_seq_facteur(A1, A);
}
// * ====================================================== *




// * ====================================================== *
void Rec_facteur(Ast * A) 
{
	int v ;
	int trouve ;
	switch (lexeme_courant().nature) 
	{

		case ENTIER:
			*A = creer_valeur(lexeme_courant().valeur) ;
			avancer();
		break;

		case PARO:
			avancer();
			Rec_eag(A);
			if (lexeme_courant().nature == PARF) {
				avancer();
			} else {
				printf("ERREUR : Syntaxe (Parenthèses)\n");
				exit(1);
			}
		break;

    	case IDF:
		
	
	  		trouve = estPresentTS( lexeme_courant().chaine, &v ) ;
	  		if (trouve)
	  			*A = creer_idf(lexeme_courant().chaine) ;
			else
			{
				printf("ERREUR :idf  11\n");
				exit(1);
			}
			avancer ();
    	break;

		default:
			printf("ERREUR: Syntaxe (Facteur)\n");
			exit(1);
	}
}
// * ====================================================== *




// * ====================================================== *
void Rec_suite_seq_facteur(Ast Ag, Ast * A) 
{
	Ast Ad, A1;
	TypeOperateur Op;
	switch (lexeme_courant().nature) 
	{

		case MUL:
		case DIV:
			Rec_op2(&Op);
			Rec_facteur(&Ad);
			A1 = creer_operation(Op, Ag, Ad);
			Rec_suite_seq_facteur(A1, A);
		break;
		default:
			*A = Ag;
			break; // epsilon
	}
}
// * ====================================================== *



// * ====================================================== *
void Rec_op1 (TypeOperateur * Op) 
{
	switch (lexeme_courant().nature) 
	{
		case PLUS:
			*Op = N_PLUS;
			avancer();
		break;
		case MOINS:
			*Op = N_MOINS;
			avancer();
		break;
		default:
			printf("ERREUR: Syntaxe (Opérateur) (Rec_op1)\n");
			exit(1);
	}
}
// * ====================================================== *



// * ====================================================== *
void Rec_op2 (TypeOperateur * Op) 
{
	switch (lexeme_courant().nature) 
	{
		case MUL:
			*Op = N_MUL;
			avancer();
			break;
		case DIV:
			*Op = N_DIV;
			avancer();
			break;
		default:
			printf("ERREUR: Syntaxe (Opérateur) (Rec_op2)\n");
			exit(1);
	}
}
// * ====================================================== *



// * ====================================================== *
void rec_seq_aff() 
{
  switch (lexeme_courant().nature) 
  {

    case IDF:
      rec_aff();
      rec_seq_aff();
    break;

    default: // Epsilon
      break;
  }
}
// * ====================================================== *



// * ====================================================== *
void rec_aff () 
{
  Ast A;
  int v ;
  char idf[250] ;
  if (lexeme_courant().nature == IDF) 
  { 
	strcpy(idf,lexeme_courant().chaine) ;
	avancer(); 
  }
  else 
  {
    printf("ERREUR : Syntaxe IDF (rec_aff)\n");
    exit(1);
  }
  if (lexeme_courant().nature == AFF) 
  {
	 avancer(); 
  }
  else 
  {
    printf("ERREUR : Syntaxe AFF (rec_aff)\n");
    exit(1);
  }
  Rec_eag(&A);
//   affic (A) ;
  v = evaluation(A) ;
  insererTS (idf,v) ;
  if (lexeme_courant().nature == SEPINST) 
  { 
	avancer();
  	afficheTS() ;
  }
  else 
  {
    printf("ERREUR : Syntaxe SEPINST (rec_aff)\n");
    exit(1);
  }
}
// * ====================================================== *



// * ====================================================== *
void Rec_pgm(Ast *A)
{
		 Rec_seq_inst(A);
}
// * ====================================================== *



// * ====================================================== *
void Rec_seq_inst ( Ast * A) 
{
	Ast A1 ;

	Rec_inst (&A1) ;

	Rec_suite_seq_inst (A1, A) ;
}
// * ====================================================== *



// * ====================================================== *
void Rec_suite_seq_inst (Ast A1, Ast* A ) 
{
	Ast A2 ;
	
	switch (lexeme_courant().nature)

	{
		case SEPINST : 
			avancer() ;
			if (lexeme_courant().nature != FIN_SEQUENCE && lexeme_courant().nature  != SINON 
				&& lexeme_courant().nature  != FSI  && lexeme_courant().nature  != FAIT)
			{
					Rec_seq_inst (&A2) ;
			

					*A = creer_seqinst(A1,A2) ;
			}
			 else
			  {*A = A1;}

		break;
		case FIN_SEQUENCE : 
				*A = A1;
		break;
	    default:
	 		printf ("erreur  ll\n") ;
		break;
	}
}

// * ====================================================== *



// * ====================================================== *
void Rec_inst(Ast *A)
{		
		char idf[250] ;
		int v ;
		Ast Ag,Ad,Acond,Athen, Aelse,Abody,mil ;
		switch (lexeme_courant().nature)
		{
// ----------------------------------------------------
		 	case IDF: 
				strcpy(idf,lexeme_courant().chaine) ;
				Ag = creer_idf (lexeme_courant().chaine) ;
 		 		avancer();
		 		if (lexeme_courant().nature == AFF)
		 		{
					avancer() ;
		 		}
		 		else
				{
					printf ("erreur inst - idf - AFF \n") ;
			 		exit(0);
		 		};
				Rec_eag (&Ad) ;
				v = evaluation(Ad) ;
  				
				if (lexeme_courant().nature == SEPINST)
				{
					insererTS (idf,v) ;
				}
				else
				{
					printf ("erreur inst - Sepinst \n") ;
			 		exit(0);
		 		};
				*A = creer_aff (Ag,Ad) ;

			break;
// -----------------------------------------------------
			case LIRE: 
				avancer();
				if (lexeme_courant().nature == PARO)
				{
					avancer();
				}
				else 	
				{
					printf ("erreur inst paro \n ") ;
			 		exit(0);
		 		};
				if (lexeme_courant().nature == IDF)
				{
						Ag = creer_idf (lexeme_courant().chaine) ;
						avancer();
				}
				else
				{
							printf ("erreur idf lire\n") ;
							exit(0);
				};
				
				*A = creer_lire (Ag) ;
			
				if (lexeme_courant().nature==PARF)
				{
					avancer();
				}
				else
				{
						printf ("erreur PARF\n") ;
						exit(0);
				};
			break;
// -------------------------------------------------------
			case ECRIRE:
					avancer();
					if (lexeme_courant().nature==PARO)
					{
						avancer();
					}
					else
					{
						printf ("erreur ecrire \n") ;
						exit(0);
					};
					Rec_eag (&Ag) ;
					*A = creer_ecrire (Ag)	 ;
					if (lexeme_courant().nature==PARF)
					{
						avancer();
					}
					else
					{
						printf ("erreur PARF\n") ;
						exit(0);
					};
			break;

// -------------------------------------------------------

			case SI:
					avancer();
					Rec_condition(&Acond);
					if (lexeme_courant().nature == ALORS) {
						avancer();
					} else {
						printf("erreur rec_inst : manque alors dans si\n");
						exit(1);
					}
					Rec_seq_inst(&Athen);
					if (lexeme_courant().nature == SINON) {
						avancer();
					} else {
						printf("erreur rec_inst : sinon \n");
						exit(1);
					}
					Rec_seq_inst(&Aelse);
					if (lexeme_courant().nature == FSI) {
						avancer();
					} else {
						printf("erreur rec_inst : manque fsi dans si\n");
						exit(1);
					}
					*A = creer_si(Acond, Athen, Aelse);
					break;

// -------------------------------------------------------



				case TANTQUE:
					avancer();
					Rec_condition(&Acond);
					if (lexeme_courant().nature == FAIRE) {
						avancer();
					} else {
						printf("erreur rec_inst : manque faire dans tantque\n");
						exit(1);
					}
					Rec_seq_inst(&Abody);
					if (lexeme_courant().nature == FAIT) {
						avancer();
					} else {
						printf("erreur rec_inst : manque fait dans tantque\n");
						exit(1);
					}
					*A = creer_tantque(Acond, Abody);
				break;

// -------------------------------------------------------
				case POUR:
					avancer();
					if (lexeme_courant().nature == IDF) {
						Ag = creer_idf(lexeme_courant().chaine);	
						avancer();
					} else {
						printf("erreur rec_inst : variable dans pour\n");
						exit(1);
					}
					if (lexeme_courant().nature == ALLANT) {
						avancer();
					} else {
						printf("erreur rec_inst : allant dans pour\n");
						exit(1);
					}
					if (lexeme_courant().nature == DE) {
						avancer();
					} else {
						printf("erreur rec_inst : de dans pour\n");
						exit(1);
					}
					Rec_eag(&Ad);
					if (lexeme_courant().nature == VERS) {
						avancer();
					} else {
						printf("erreur rec_inst : vers dans pour\n");
						exit(1);
					}
					Rec_eag(&mil);
					if (lexeme_courant().nature == FAIRE) {
						avancer();
					} else {
						printf("erreur rec_inst : faire dans pour\n");
						exit(1);
					}
					Rec_seq_inst(&Abody);
					if (lexeme_courant().nature == FAIT) {
						avancer();
					} else {
						printf("erreur rec_inst : f pour\n");
						exit(1);
					}
					*A = creer_pour(Ag, Ad, mil, Abody);
					break;
// -------------------------------------------------------
			default:

					break;
		}		

}
// * ====================================================== *



// * ====================================================== *
void interpreter(Ast * A ) 
{
  switch((*A)->nature) 
  {
		case N_SEPINST:
			interpreter(&(*A)->gauche);
			interpreter(&(*A)->droite);
		break;
		case N_AFF:
			interpreter_aff(A);
		break;
		case N_LIRE:
			interpreter_lire(A);
		break;
		case N_ECRIRE:
			interpreter_ecrire(A);
		break;
		case N_SI :
			interpreter_si_alors_sinon( *A) ;
		break;
		case N_TANQUE :
				interpreter_tantque(*A);
		break;
		case N_POUR :
				interpreter_pour_variantde_vers(* A) ;
		break;
		default:
			printf ("erreur interpretation \n") ;
		break;
  }
}
// * ====================================================== *



// * ====================================================== *
void interpreter_aff(Ast * A) 
{
  int v =   evaluation  ((*A)->droite);
  insererTS (((*A)->gauche)->idf , v);
}
// * ====================================================== *
void interpreter_lire(Ast * A) 
{
  int v;
  printf ("Lecture au clavier : ") ;
  scanf("%d", &v);
  printf("\n") ;
  insererTS((*A)->gauche->idf, v);
}
// * ====================================================== *




// * ====================================================== *
void interpreter_ecrire(Ast* A) 
{
  int v = evaluation ((*A)->gauche);
  printf("Ecriture : %d\n", v);
}
// * ====================================================== *


// * ====================================================== *
void Rec_condition(Ast *a) {
    Ast ag, ad;
    switch (lexeme_courant().nature) {
        case NON:
            avancer();
            Rec_condition(&ad);
            *a = creer_non(ad);
        break;
    	default:
	
            Rec_eag(&ag);
            if (est_op_CMP(lexeme_courant())) {
                switch (lexeme_courant().nature) {
                    case EGAL:
                        avancer();
                        Rec_eag(&ad);
                        *a = creer_egal(ag, ad);
                        break;
                    case DIFF:
                        avancer();
                        Rec_eag(&ad);
                        *a = creer_diff(ag, ad);
                        break;
                    case INF:
                        avancer();
                        Rec_eag(&ad);
                        *a = creer_inf(ag, ad);
                        break;
                    case INFEG:
                        avancer();
                        Rec_eag(&ad);
                        *a = creer_infeg(ag, ad);
                        break;
                    case SUP:
                        avancer();
                        Rec_eag(&ad);
                        *a = creer_sup(ag, ad);
                        break;
                    case SUPEG:
                        avancer();
                        Rec_eag(&ad);
                        *a = creer_supeg(ag, ad);
                        break;
                    default:
                        break;
                }
            } else {
                *a = ag;
            }
		
            if (est_op_logique(lexeme_courant())) {
                switch (lexeme_courant().nature) {
                    case ET:
                        avancer();
                        Rec_condition(&ad);
                        *a = creer_et(*a, ad);
                        break;
                    case OU:
                        avancer();
                        Rec_condition(&ad);
                        *a = creer_ou(*a, ad);
                        break;
                    default:
                        break;
                }
            }
            break;
    }
}

// * ====================================================== *



// * ====================================================== *
int est_op_CMP(Lexeme lex) {
    return lex.nature == EGAL ||
           lex.nature == DIFF ||
           lex.nature == INF ||
           lex.nature == INFEG ||
           lex.nature == SUP ||
           lex.nature == SUPEG;
}
// * ====================================================== *




// * ====================================================== *
int est_op_logique(Lexeme lex) {
    return lex.nature == ET || lex.nature == OU;
}
// * ====================================================== *



void interpreter_si_alors_sinon(Ast A) {
    // On évalue la condition
    int condition = valeur_booleenne(A->gauche);

    // On applique l'opérateur booléen en fonction de la valeur de la condition
    switch (A->Op_bool) {
        case N_NON:
            condition = !condition;
            break;
        case N_ET:
            condition = condition && valeur_booleenne(A->droite);
            break;
        case N_OU:
            condition = condition || valeur_booleenne(A->droite);
            break;
        default:
            printf("ERREUR : opérateur booléen non reconnu\n");
            exit(1);
    }

    // On exécute l'instruction appropriée en fonction de la valeur de la condition
    if (!condition) {
        interpreter(&(A->milieu));
    } else {
        interpreter(&(A->droite));
    }
}

// Fonction pour évaluer une expression booléenne
int valeur_booleenne(Ast A) {
    // Si le nœud n'est pas de type CMP, on retourne la valeur de l'expression arithmétique


    if (A->nature == N_BOOL) {
        switch (A->Op_bool) {
            case N_NON:
                return !valeur_booleenne(A->gauche);
            case N_ET:
                return valeur_booleenne(A->gauche) && valeur_booleenne(A->droite);
            case N_OU:
                return valeur_booleenne(A->gauche) || valeur_booleenne(A->droite);
            default:
                printf("ERREUR : opérateur booléen non reconnu\n");
                exit(1);
        }
    } else if (A->nature == N_CMP) {
        int valeurg = evaluation(A->gauche);
        int valeurd = evaluation(A->droite);
        switch (A->Comparaison) {
            case N_EG:
                return (valeurg == valeurd);
            case N_SUP:
                return (valeurg > valeurd);
            case N_SUPEG:
                return (valeurg >= valeurd);
            case N_INF:
                return (valeurg < valeurd);
            case N_INFEG:
                return (valeurg <= valeurd);
            case N_DIFF:
                return (valeurg != valeurd);
            default:
                printf("ERREUR : opérateur de comparaison non reconnu\n");
                exit(1);
        }
    } else {
        printf("ERREUR : opérateur booléen ou de comparaison attendu\n");
        exit(1);
    }
}



void interpreter_tantque(Ast A) {
    while (valeur_booleenne(A->gauche)) {
        interpreter(&(A->droite));
    }
}



void interpreter_pour_variantde_vers(Ast A) {
    Ast variable = A->gauche;
    int debut = evaluation(A->droite->gauche);
    int fin = evaluation(A->droite->droite);

    for (int i = debut; i <= fin; i++) {
        insererTS(variable->idf, i);
        interpreter(&(A->milieu));
    }
}