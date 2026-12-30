#include <string.h>
#include <stdlib.h> 
#include <stdio.h> 

#include "lecture_caracteres.h"
#include "analyse_lexicale.h"
#include "analyse_syntaxique.h"
#include "type_ast.h"
#include "ast_parcours.h"
 int main (int argc, char *argv[]) {

   Ast arbre ;
   switch (argc) {
        case 1:
		// demarre l'analyse lexicale sur stdin
                   analyser ("",&arbre) ; 
                break ;
        case 2:
		// demarre l'analyse lexicale sur le fichier transmis en argument
   		          
                   analyser(argv[1],&arbre)  ;

          
                  //  printf("%d" ,evaluation(arbre)) ;
    //    printf("=======>  resultat final  <======= \n==========>     %d     <========== \n      ",resultat);
                break ;
        default:
                printf("=======>   nombre d'arguments incorrects !\n");
                exit(1) ;
   } ;
     return 0 ;
 }