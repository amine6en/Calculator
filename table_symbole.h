#ifndef ___TS___
#define ___TS___

#define LIDF 20  // nombre maximum de caractéres pour un IDF 
#define NBMAXSYMB 100  // nombre maximum d'IDF 
#define RED  "\x1B[32;1m"
#define GRN  "\x1B[31;1m"
#define YEL  "\x1B[34m"
#define BLU  "\x1B[33;1m"
#define BLUBOLD "\x1B[35m"   
#define MAG   "\x1B[34;5m"
#define CYN   "\x1B[37m"
#define WHT   "\x1B[36m"
#define RESET "\x1B[0m"
typedef struct {
   char nom[LIDF] ; // nom d'un identificateur
   int valeur ;     // valeur de cet identificateur
} Couple ;



extern void initTS() ; 
// intialise la TS en effectant 0 à NbSymb

extern void afficheTS() ;
// affiche le contenu complet de la TS 

extern int estPresentTS(char *idf, int *v ) ;
// si un couple (idf, v') est present dans la table alors 
//      affecte v' à *v 
//      estPresentTS renvoie vrai
// sinon
//      estPresentTS renvoie faux

extern void insererTS(char *idf, int v) ;
// si un couple (idf,v') est present dans la table alors 
//      remplace la valeur v' par v 
// sinon
//      ajoute le couple (idf,v) dans la TS

#endif
