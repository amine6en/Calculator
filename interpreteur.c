
#include <stdio.h>

#include "analyse_syntaxique.h"
#include "ast_parcours.h"
#include "table_symbole.h"

// void sort
// void menu()
// {
//    int entrer ;
//    switch (entrer)
//    {
//    case 0:
//       afficheTS () ;
//       break;
//    case 1: 

   
//    default:
//       break;
//    }
// }

int main (int argc, char *argv[]) {


      if (argc >= 1) {

         Ast A;
         int i = 0 ;
         printf (RED">>>  "RESET) ;
         freopen("/dev/tty", "r", stdin);

         char input[100];
         fgets(input, 100, stdin);
         FILE * file = fopen ("entrees/ev1.txt", "w") ;
         fputs(input , file) ;
         fclose (file) ;
	      analyser("entrees/ev1.txt", &A);
	   // printf("Resultat : %d\n", evaluation(A)); 
         while (i == 0 )
         {
                  printf (RED">>>  "RESET) ;
                  freopen("/dev/tty", "r", stdin);
                  char input[100];
                  fgets(input, 100, stdin);
                  file = fopen ("entrees/ev1.txt", "w") ;
                  fputs(input , file) ;
                  fclose (file) ;
	               analyser("entrees/ev1.txt", &A);
         }
      }
   else 
   {

		printf("Il faut donner un nom de fichier en argument !");
		return 1; 

   }; 
   
   
   


   return 0;
}
