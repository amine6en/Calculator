#include <string.h>
#include <stdlib.h> 
#include <stdio.h> 

#include "lecture_caracteres.h"
#include "analyse_lexicale.h"

   /* --------------------------------------------------------------------- */


/* Les variables et fonctions locales au module */

Lexeme lexeme_en_cours ;	/* le lexeme courant */

 void ajouter_caractere (char *s, char c);
 Nature_Caractere nature_caractere (char c);
 int est_separateur(char c ) ;
 int est_chiffre(char c ) ;
 int est_lettre(char c ) ;
 int est_symbole(char c ) ;
 void reconnaitre_lexeme();

 /* --------------------------------------------------------------------- */

 void demarrer(char *nom_fichier) {
    demarrer_car(nom_fichier);
    avancer();
 }
/* --------------------------------------------------------------------- */
   char motCle[NB_MOTCLE][20] = {"lire", "ecrire","si",
    "alors", "sinon", "fsi", "tantque", "faire", "fait","allant","pour" ,"vers","de"};
   char opBool[NB_OPBOOL][20] = {"et", "ou", "non"};

/* --------------------------------------------------------------------- */
 /* --------------------------------------------------------------------- */

 void avancer() {
    reconnaitre_lexeme();
 } 

 /* --------------------------------------------------------------------- */

 Lexeme lexeme_courant() {
    return lexeme_en_cours;
 } 

 /* --------------------------------------------------------------------- */

 int fin_de_sequence() {
    return lexeme_en_cours.nature == FIN_SEQUENCE;
 }

 /* --------------------------------------------------------------------- */

 void arreter() {
    arreter_car() ;
 }

 /* --------------------------------------------------------------------- */


 // reconnaissance d'un nouveau lexeme
 // etat initial : le caractere courant est soit separateur 
 //                soit le 1er caractere d'un lexeme
 // etat final : 
 //       - un nouveau lexeme est reconnu dans lexeme_en_cours
 //       - le caractere courant est soit la fin de fichier, 
 //		soit un separateur,  soit le 1er caractere d'un lexeme

void reconnaitre_lexeme() {
  typedef enum {E_INIT, E_ENTIER, E_FIN, E_VARIABLE ,E_AFF,E_CMP} Etat_Automate ;
  Etat_Automate etat=E_INIT;

  // on commence par lire et ignorer les separateurs
  while (est_separateur(caractere_courant())) {
    avancer_car() ;
  } ;

  lexeme_en_cours.chaine[0] = '\0' ;

  // on utilise ensuite un automate pour reconnaitre et construire le prochain lexeme

  while (etat != E_FIN) {

    switch (etat) {

    case E_INIT: // etat initial

    switch(nature_caractere(caractere_courant())) {

      case C_FIN_SEQUENCE: 
        lexeme_en_cours.nature = FIN_SEQUENCE;
        etat = E_FIN;
        break ;

      case CHIFFRE: 
        lexeme_en_cours.nature = ENTIER;
        lexeme_en_cours.ligne = numero_ligne();
        lexeme_en_cours.colonne = numero_colonne();
        ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
        lexeme_en_cours.valeur = caractere_courant() - '0';
        etat = E_ENTIER;
        avancer_car() ;
        break ;
      case SYMBOLE: 
        lexeme_en_cours.ligne = numero_ligne();
          lexeme_en_cours.colonne = numero_colonne();
        ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
          switch (caractere_courant()) {
            case '+':
              lexeme_en_cours.nature = PLUS;
              etat = E_FIN;
              avancer_car() ;
              break;
            case '-':
              lexeme_en_cours.nature = MOINS;
              etat = E_FIN;
              avancer_car() ;
              break;
            case '*':
              lexeme_en_cours.nature = MUL;
              etat = E_FIN;
              avancer_car() ;
              break;
            case '/':
              lexeme_en_cours.nature = DIV;
              etat = E_FIN;
              avancer_car() ;
              break;
            case '(':
              lexeme_en_cours.nature = PARO;
              etat = E_FIN;
              avancer_car() ;
              break;
            case ')':
              lexeme_en_cours.nature = PARF;
              etat = E_FIN;
              avancer_car() ;
              break;
            case ';':
              lexeme_en_cours.nature = SEPINST;
              etat = E_FIN;
              avancer_car() ;
              break;
            case ':':
              lexeme_en_cours.nature = AFF;
              etat = E_AFF;
              avancer_car() ;
              break;
            case '>' : 
                  etat = E_CMP;
            break;

            case '<':
                  etat = E_CMP;
            break;
            
            case '=':
                  etat = E_CMP;
            break;
            case '!':
                  etat = E_CMP;
            break;
            default:
              printf("Erreur_Lexicale : caractere inconnu %c (1)\n", caractere_courant());
              exit(0) ;
            } ;
            
          break ;

      case LETTRE:
        lexeme_en_cours.nature = IDF;
        lexeme_en_cours.ligne = numero_ligne();
        lexeme_en_cours.colonne = numero_colonne();
        ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
        etat = E_VARIABLE;
        avancer_car() ;
        break ;

      default:
        printf("Erreur_Lexicale : caractere inconnu %c (2)\n", caractere_courant());
       exit(0) ;
    };
    break ;
    case E_AFF :
          if (caractere_courant()== '=')
          {
              etat = E_FIN;
              ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
          }
                
          else
          {
              printf ("erreur aff \n") ;
              exit (1) ;
          }
           avancer_car() ;
    break;
            
    case E_ENTIER:  // reconnaissance d'un entier
      switch(nature_caractere(caractere_courant())) {
        case CHIFFRE:
          ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
          lexeme_en_cours.valeur = lexeme_en_cours.valeur * 10 + caractere_courant() - '0';
          etat = E_ENTIER;
          avancer_car ();
          break ;

        default:
                    etat = E_FIN;
            } ;

      case E_FIN:  // etat final
    break ;

    case E_VARIABLE: // On est entrain de lire un nom de variable
      switch(nature_caractere(caractere_courant())) 
      {

        case LETTRE:
          ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
          etat = E_VARIABLE;
          avancer_car ();
          break ;
        case CHIFFRE:
          ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
          etat = E_VARIABLE;
          avancer_car ();
          break ;

        default:
          etat = E_FIN;
      };

      EstMotCle ();
      op_bool() ;
    break ;
    case E_CMP :
    
        switch (caractere_courant())
        {
            case '>' : 
                avancer_car() ;
                if (caractere_courant() == '='   )
                {
                     lexeme_en_cours.nature = SUPEG;
                    lexeme_en_cours.ligne = numero_ligne();
                    lexeme_en_cours.colonne = numero_colonne();
                    ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
                    etat = E_FIN;
                    avancer_car() ;
                }
                else if (caractere_courant() == ' ')
                {
                    lexeme_en_cours.nature = SUP;
                    lexeme_en_cours.ligne = numero_ligne();
                    lexeme_en_cours.colonne = numero_colonne();
                    ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
                    etat = E_FIN;
                    avancer_car() ;
                }
                
                else
                {
                      printf ("erreur lexicale CMP \n" ) ;
                      exit (1) ;
                }

            break;
            case '<':
                 avancer_car() ;
                if (caractere_courant() == '='   )
                {
                     lexeme_en_cours.nature = INFEG;
                    lexeme_en_cours.ligne = numero_ligne();
                    lexeme_en_cours.colonne = numero_colonne();
                    ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
                    etat = E_FIN;
                    avancer_car() ;
                }
                else if (caractere_courant() == ' ')
                {
                    lexeme_en_cours.nature = INF;
                    lexeme_en_cours.ligne = numero_ligne();
                    lexeme_en_cours.colonne = numero_colonne();
                    ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
                    etat = E_FIN;
                    avancer_car() ;
                }
                
                else
                {
                      printf ("erreur lexicale CMP \n" ) ;
                      exit (1) ;
                }
            break;
            case '=':
                avancer_car() ;
                if (caractere_courant() == '='   )
                {
                     lexeme_en_cours.nature = EGAL;
                    lexeme_en_cours.ligne = numero_ligne();
                    lexeme_en_cours.colonne = numero_colonne();
                    ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
                    etat = E_FIN;
                    avancer_car() ;
                }               
                else
                {
                      printf ("erreur lexicale CMP \n" ) ;
                      exit (1) ;
                }
            break;
            case '!':
                avancer_car() ;
                if (caractere_courant() == '='   )
                {
                     lexeme_en_cours.nature = DIFF;
                    lexeme_en_cours.ligne = numero_ligne();
                    lexeme_en_cours.colonne = numero_colonne();
                    ajouter_caractere (lexeme_en_cours.chaine, caractere_courant()) ;
                    etat = E_FIN;
                    avancer_car() ;
                }               
                else
                {
                      printf ("erreur lexicale CMP \n" ) ;
                      exit (1) ;
                }
            break;
        default:
        
          break;
        }






        
         



    } ; // fin du switch(etat)
  } ; // fin du while (etat != fin)
}

 /* --------------------------------------------------------------------- */

 // cette fonction ajoute le caractere c a la fin de la chaine s 
 // (la chaine s est donc modifiee)

 void ajouter_caractere (char *s, char c) {
int l ;

l = strlen(s) ;
s[l] = c ;
s[l+1] = '\0' ;
 } ;

 /* --------------------------------------------------------------------- */

 Nature_Caractere nature_caractere (char c) {
   if (fin_de_sequence_car(c)) return C_FIN_SEQUENCE;
   if (est_chiffre(c)) return CHIFFRE;
   if (est_symbole(c)) return SYMBOLE;
  if (est_lettre(c)) return LETTRE;
   return ERREUR_CAR ;
 }
 /* --------------------------------------------------------------------- */

 // vaut vrai ssi c designe un caractere separateur
 int est_separateur(char c) { 
    return c == ' ' || c == '\t' || c == '\n' ;
 }

 /* --------------------------------------------------------------------- */

 // vaut vrai ssi c designe un caractere chiffre
 int est_chiffre(char c) {
    return c >= '0' && c <= '9' ;
 }

 /* --------------------------------------------------------------------- */

int est_lettre (char c) {
  if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) { return 1; }
  return 0;
}

 // vaut vrai ssi c designe un caractere correspondant a un symbole arithmetique
 int est_symbole(char c)  {

  switch (c) {
    case '+':  
    case '-':  
    case '*':
    case '/':
    case '(':
    case ')':
    case ';':
    case ':':
    case '>':
    case '<':
    case '=':
    case '!' :
    
   
      return 1;

    default:
        return 0;
      } 
 }


 /* --------------------------------------------------------------------- */

 // renvoie la chaine de caracteres correspondant a la nature du lexeme
 char *Nature_vers_Chaine (Nature_Lexeme nature) {
switch (nature) {
  case ENTIER: return "ENTIER" ;
  case PLUS: return "PLUS" ;
  case MOINS: return "MOINS" ;             
  case MUL: return "MUL" ;              
  case DIV: return "DIV" ;
  case PARO: return "PARO" ;
  case PARF: return "PARF" ;
  case AFF: return "AFF";
  case SEPINST: return "SEPINST";
  case IDF: return "IDF";
  case LIRE: return "LIRE";
  case ECRIRE: return "ECRIRE";
  case SI: return "SI";
  case ALORS: return "ALORS";
  case SINON: return "SINON";
  case FSI: return "FSI";
  case TANTQUE: return "TANTQUE";
  case FAIRE: return "FAIT";
  case FAIT: return "FAIRE";
  case FIN_SEQUENCE: return "FIN_SEQUENCE" ;  
  case INF: return "INF";
  case SUP: return "SUP";
  case INFEG: return "INFEG";
  case SUPEG: return "SUPEG";
  case EGAL: return "EGAL";
  case DIFF: return "DIFF";
  case ET: return "ET";
  case NON: return "NON";
  case OU: return "OU";
  case POUR: return "POUR";
  case ALLANT: return "ALLANT";
  case VERS: return "VERS";
  case DE: return "DE";
  default: return "ERREUR" ;            
} ;
 } 

 /* --------------------------------------------------------------------- */

 // affiche a l'ecran le lexeme l
 void afficher(Lexeme l) {

    switch (l.nature) {
       case FIN_SEQUENCE: 
          break;
       default: 
          printf("(ligne %d, ", l.ligne);
          printf("colonne %d) : ",l.colonne);
    printf("[") ;
          printf("nature = %s", Nature_vers_Chaine(l.nature)) ;
          printf(", chaine = %s, ", l.chaine) ;
          switch(l.nature) {
               case ENTIER:
                    printf("valeur = %d", l.valeur);
               default:
                    break;
          } ;
    printf("]") ;
} ;
 }

	void EstMotCle (){
		for (int i=0 ; i<NB_MOTCLE ; i++){
			if (strcmp(lexeme_en_cours.chaine, motCle[i]) == 0) {
				switch(i) {
					case 0: lexeme_en_cours.nature = LIRE; break ;
					case 1: lexeme_en_cours.nature = ECRIRE; break ;
          case 2: lexeme_en_cours.nature = SI; break;
          case 3: lexeme_en_cours.nature = ALORS; break;
          case 4: lexeme_en_cours.nature = SINON; break;
          case 5: lexeme_en_cours.nature = FSI; break;
          case 6: lexeme_en_cours.nature = TANTQUE; break;
          case 7: lexeme_en_cours.nature = FAIRE; break;
          case 8: lexeme_en_cours.nature = FAIT; break; 
          case 9: lexeme_en_cours.nature = ALLANT; break;       
          case 10: lexeme_en_cours.nature = POUR; break;
          case 11: lexeme_en_cours.nature = VERS; break;   
          case 12: lexeme_en_cours.nature = DE; break;
				default: break ;
				}
			}
		}
	}	
 /* --------------------------------------------------------------------- */

void op_bool(){
   int i;
   for (i=0; i < NB_OPBOOL; i++){
      if (strcmp(lexeme_en_cours.chaine, opBool[i]) == 0) {
         switch(i) {
            case 0: lexeme_en_cours.nature = ET; break;
            case 1: lexeme_en_cours.nature = OU; break;
            case 2: lexeme_en_cours.nature = NON; break;
            default: break;
            }
        }
      }
}