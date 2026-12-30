#include <string.h>
#include <stdio.h>
#include "table_symbole.h"

Couple TS[NBMAXSYMB] ;  // la variable Table des Symboles
int NbSymb = 0; 

extern void initTS()
{
    NbSymb = 0 ;
}


#include <stdio.h>

void afficheTS() {
    int i = 0;
    while (i < NbSymb) {
        printf(RED"Nom de la variable :"RESET" %s "           RED"Valeur de la variable :"RESET" %d ""\n", TS[i].nom, TS[i].valeur);
        i++;
    }
}



extern void insererTS(char *idf, int v) 
{

        int i;
        for (i=0; i< NbSymb; i++)
        {
            if (strcmp(idf,TS[i].nom)==0)
            {
                TS[i].valeur=v;
				break ;
            }
        }
		if (i == NbSymb) { 
            strcpy (TS[NbSymb].nom,idf) ;
            TS[NbSymb].valeur = v ;
            NbSymb +=1 ;
		}
 
}


extern int estPresentTS(char *idf, int *v ) 
{
    int i = 0 ;
    while (i < NbSymb )
    {
        if (0 == strcmp ( idf,TS[i].nom) ) 
        {
            *v = TS[i].valeur ;
            return 1 ;
        }
        i++ ;
    }
    return 0 ;
    
}