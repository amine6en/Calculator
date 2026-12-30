#include <stdlib.h>
#include <stdio.h> 
#include <string.h>
#include "type_ast.h"


Ast creer_operation(TypeOperateur opr , Ast opde_gauche , Ast opde_droit) 
{
      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = OPERATION;
      expr->operateur = opr;
      if (opde_gauche == NULL || opde_droit == NULL) {
         printf("ERREUR_EXPRESSION 10\n") ;
	 exit(1) ;
      } else {
         expr->gauche = opde_gauche;
         expr->droite = opde_droit;
      } ;
      return expr ;
}

Ast creer_valeur(int val) { 
      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = VALEUR;
      expr->valeur = val;
      return expr ;
}

Ast creer_seqinst ( Ast opde_gauche , Ast opde_droit) 
{
      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_SEPINST;
      strcpy (expr->idf , "N_SEPINST");
      // printf ("%s \n",expr->idf);

      if (opde_gauche == NULL || opde_droit == NULL) 
      {
         printf("ERREUR_EXPRESSION 9\n") ;
	      exit(1) ;
      } else 
      {
         expr->gauche = opde_gauche;
         expr->droite = opde_droit;
      } ;
      return expr ;
}


Ast creer_idf (char v[]) 
{
      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_IDF;
      strcpy (expr->idf , v);
      expr->droite = NULL ;
      expr->gauche = NULL ;
      // printf ("%s \n",expr->idf);
      return expr ;
}

Ast creer_aff  ( Ast opde_gauche , Ast opde_droit) 
{
      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_AFF;
      strcpy (expr->idf , "N_AFF");
      // printf ("%s \n",expr->idf);

      if (opde_gauche == NULL || opde_droit == NULL) 
      {
         printf("ERREUR_EXPRESSION 8\n") ;
	      exit(1) ;
      } else 
      {
         expr->gauche = opde_gauche;
         expr->droite = opde_droit;
      } ;
      return expr ;
}


Ast creer_ecrire ( Ast opde_gauche ) 
{
      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_ECRIRE;
      strcpy (expr->idf , "N_ECRIRE");
      expr->droite = NULL ;
      // printf ("%s \n",expr->idf);

      if (opde_gauche == NULL ) 
      {
         printf("ERREUR_EXPRESSION 7\n") ;
	      exit(1) ;
      } else 
      {
         expr->gauche = opde_gauche;
      } ;
      return expr ;
}

Ast creer_lire ( Ast opde_gauche ) 
{
      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_LIRE;
      strcpy (expr->idf , "N_LIRE");
      expr->droite = NULL ;
      // printf ("%s \n",expr->idf);

      if (opde_gauche == NULL ) 
      {
         printf("ERREUR_EXPRESSION 6\n") ;
	      exit(1) ;
      } else 
      {
         expr->gauche = opde_gauche;
      } ;
      return expr ;
}


Ast creer_si(Ast Acond, Ast Athen, Ast Aelse) {
    Ast a = (Ast)malloc(sizeof(NoeudAst));
    if (a == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer de la memoire\n");
        exit(EXIT_FAILURE);
    }
    if ( Acond == NULL || Athen == NULL || Aelse == NULL) 
    {
         printf("Erreur : un ou plusieurs arbres sont vides\n") ;
	      exit(1) ;
    }
    strcpy (a->idf , "N_SI");
    a->nature = N_SI;
    a->gauche = Acond;
    a->milieu = Athen;
    a->droite = Aelse;
    return a;
}


Ast creer_egal(Ast gauche, Ast droite) 
{
      Ast expr ;
      expr = (Ast) malloc (sizeof(NoeudAst));
      expr->nature = N_CMP;
      expr->Comparaison = N_EG;
      strcpy (expr->idf , "N_EG");
      if (gauche == NULL || droite == NULL) {
         printf("ERREUR_EXPRESSION 5\n") ;
	         exit(1) ;
      } else {
         expr->gauche = gauche;
         expr->droite = droite;
      } ;
      return expr ;
}


Ast creer_diff(Ast gauche, Ast droite) 
{
    Ast expr ;
    expr = (Ast) malloc (sizeof(NoeudAst));
    expr->nature = N_CMP;
    expr->Comparaison = N_DIFF;
    strcpy (expr->idf , "N_DIFF");
    if (gauche == NULL || droite == NULL) {
        printf("ERREUR_EXPRESSION 4 \n") ;
        exit(1) ;
    } else {
        expr->gauche = gauche;
        expr->droite = droite;
    }
    return expr ;
}

Ast creer_inf(Ast gauche, Ast droite) 
{
    Ast expr ;
    expr = (Ast) malloc (sizeof(NoeudAst));
    expr->nature = N_CMP;
    expr->Comparaison = N_INF;
    strcpy (expr->idf , "N_INF");
    if (gauche == NULL || droite == NULL) {
        printf("ERREUR_EXPRESSION 3\n") ;
        exit(1) ;
    } else {
        expr->gauche = gauche;
        expr->droite = droite;
    }
    return expr ;
}

Ast creer_infeg(Ast gauche, Ast droite) 
{
    Ast expr ;
    expr = (Ast) malloc (sizeof(NoeudAst));
    expr->nature = N_CMP;
    expr->Comparaison = N_INFEG;
    strcpy (expr->idf , "N_INFEG");
    if (gauche == NULL || droite == NULL) {
        printf("ERREUR_EXPRESSION 2\n") ;
        exit(1) ;
    } else {
        expr->gauche = gauche;
        expr->droite = droite;
    }
    return expr ;
}

Ast creer_sup(Ast gauche, Ast droite) 
{
    Ast expr = (Ast) malloc(sizeof(NoeudAst));
    expr->nature = N_CMP;
    expr->Comparaison = N_SUP;
    strcpy(expr->idf, "N_SUP");
    if (gauche == NULL || droite == NULL) {
        printf("ERREUR_EXPRESSION 1\n");
        exit(1);
    } else {
        expr->gauche = gauche;
        expr->droite = droite;
    }
    return expr;
}

Ast creer_supeg(Ast gauche, Ast droite) 
{
    Ast expr = (Ast) malloc (sizeof(NoeudAst));
    if (gauche == NULL || droite == NULL) {
        printf("ERREUR_EXPRESSION\n") ;
        exit(1);
    } else {
        expr->nature = N_CMP;
        expr->Comparaison = N_SUPEG;
        strcpy(expr->idf, "N_SUPEG");
        expr->gauche = gauche;
        expr->droite = droite;
    }
    return expr;
}


Ast creer_et(Ast gauche, Ast droite) {
    Ast expr;
    expr = (Ast) malloc(sizeof(NoeudAst));
    expr->nature = N_BOOL;
    expr->Op_bool = N_ET;
    strcpy(expr->idf, "N_ET");
    if (gauche == NULL || droite == NULL) {
        printf("ERREUR_EXPRESSION\n");
        exit(1);
    } else {
        expr->gauche = gauche;
        expr->droite = droite;
    }
    return expr;
}

Ast creer_ou(Ast gauche, Ast droite) {
    Ast expr;
    expr = (Ast) malloc(sizeof(NoeudAst));
    expr->nature = N_BOOL;
    expr->Op_bool = N_OU;
    strcpy(expr->idf, "N_OU");
    if (gauche == NULL || droite == NULL) {
        printf("ERREUR_EXPRESSION\n");
        exit(1);
    } else {
        expr->gauche = gauche;
        expr->droite = droite;
    }
    return expr;
}

Ast creer_non(Ast expr) 
{
    Ast non_expr;
    non_expr = (Ast) malloc (sizeof(NoeudAst));
    non_expr->nature = N_BOOL;
    non_expr->Op_bool = N_NON;
    strcpy(expr->idf, "N_NON");
    if (expr == NULL) {
        printf("ERREUR_EXPRESSION\n");
        exit(1);
    } else {
        non_expr->gauche = expr;
    }
    return non_expr;
}


Ast creer_tantque(Ast Acond, Ast Abody) {
    if (Acond == NULL || Abody == NULL) {
        fprintf(stderr, "Erreur : un ou plusieurs arbres sont vides\n");
        exit(EXIT_FAILURE);
    }
    Ast a = (Ast)malloc(sizeof(NoeudAst));
    if (a == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer de la memoire\n");
        exit(EXIT_FAILURE);
    }
    a->nature = N_TANQUE;
    a->gauche = Acond;
    a->droite = Abody;
    return a;
}


Ast creer_pour(Ast ag, Ast ad, Ast mil, Ast abody) {
    if (ag == NULL || ad == NULL || mil == NULL || abody == NULL) {
        fprintf(stderr, "Erreur : un ou plusieurs arbres sont vides\n");
        exit(EXIT_FAILURE);
    }
    Ast A = (Ast)malloc(sizeof(NoeudAst));
    if (A == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer de la memoire\n");
        exit(EXIT_FAILURE);
    }
    A->nature = N_POUR;
    A->gauche = ag;
    A->droite = (Ast)malloc(sizeof(NoeudAst));
    if (A->droite == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer de la memoire\n");
        exit(EXIT_FAILURE);
    }
    A->droite->nature = N_DE_VERS;
    A->droite->gauche = ad;
    A->droite->droite = mil;
    A->milieu = abody;
    return A;
}