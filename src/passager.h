#ifndef PASSAGER_H
#define PASSAGER_H
#include "commun.h"   /* type Date du groupe */

#define MAX_PASSAGERS  500
#define SEUIL_SILVER   100
#define SEUIL_GOLD     500
#define SEUIL_PLATINUM 1000

typedef struct {
    char id[8];               /* P0001 : identique au login */
    char cin[9];
    char nom[31], prenom[31];
    Date naissance;
    char sexe;                /* 'H' ou 'F' */
    char nationalite[31];
    char tel[16];
    char email[61];
    char adresse[81];
    int  newsletter, assistance;
    int  points, vols;
    int  bloque;
    char motif[61];           /* "-" si non bloque */
} Passager;

typedef struct { char id[8]; char date[11]; double montant; int points; } Historique;

/* CRUD sur fichier texte : retour 1 = succes, 0 = echec */
int      ajouter_passager(const char *filename, Passager p);
int      modifier_passager(const char *filename, const char *id, Passager nouv);
int      supprimer_passager(const char *filename, const char *id);
Passager chercher_passager(const char *filename, const char *id);   /* id "" si absent */

int  charger_passagers(const char *filename, Passager t[], int max);
void generer_id(const char *filename, char id[8]);
const char *verifier_passager(const char *filename, Passager p);    /* NULL si valide */
void trier_par_nom(Passager t[], int n, int ordre);                /* 1 : A-Z, -1 : Z-A */
int  correspond(Passager p, const char *cle);
int  calculer_age(Date naissance);

int  calculer_points(double montant);
const char *niveau_fidelite(int points);
int  remise(int points);

int  ajouter_historique(const char *filename, const char *id, double montant);
int  charger_historique(const char *filename, const char *id, Historique t[], int max);
#endif
