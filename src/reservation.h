#ifndef RESERVATION_H_INCLUDED
#define RESERVATION_H_INCLUDED

#include <stdio.h>
#include <string.h>

#include <gtk/gtk.h>

#define FICHIER_RESERVATIONS "../data/reservations.txt"
#define FICHIER_VOLS_RES "../data/vols-reservation.txt"

typedef struct
{
    int jour;
    int mois;
    int annee;
} DateRes;

typedef struct
{
    char id_res[20];        // N° réservation 
    char id_passager[20];   // ID passager (CIN)
    char num_vol[20];       // N° vol 
    DateRes date_res;       // Date de la réservation
    char classe[20];        // Economique, Affaires, Premiere
    char siege[10];         
    int repas;              // 1 = oui, 0 = non
    int pmr;                // 1 = oui , 0 = non
    int bagages;            // Nombre de bagages supp (+30 DT / bagage)
    double prix_total;      // Prix total en DT
    char statut[20];        // Confirmee, En_attente, Annulee
} Reservation;

// Structure auxiliaire pour lire les vols et vérifier les horaires / prix de base
typedef struct
{
    char num_vol[20];
    char depart[30];
    char destination[30];
    DateRes date_vol;
    int heure_dep;          
    int heure_arr;          
    double prix_base;
} VolInfo;

// Fonctions CRUD  
int ajouter_reservation(char *filename, Reservation r);
int modifier_reservation(char *filename, char *id_res, Reservation nouv);
int supprimer_reservation(char *filename, char *id_res);
Reservation chercher_reservation(char *filename, char *id_res);

// Fonctions spécifiques et optionnelles
double calculer_prix_reservation(double prix_base, char *classe, int repas, int bagages, double remise_fidelite);
int verifier_conflit_horaire(char *file_res, char *file_vols, char *id_passager, VolInfo nouveau_vol);
int modifier_siege_passager(char *filename, char *id_res, char *nouveau_siege);
double annuler_reservation_passager(char *filename, char *id_res, double heures_avant_depart);


int verifier_reservation(char *filename, Reservation r, char *message);
int chercher_vol_res(char *file_vols, char *num_vol, VolInfo *v);
double heures_avant_vol(VolInfo v);
DateRes aujourdhui_res(void);
void nouvel_id_res(char *filename, char *id_res);
void afficher_reservations(GtkWidget *liste, char *filename, char *id_passager,
                           char *num_vol, char *classe, char *statut);
void afficher_vols_res(GtkWidget *liste, char *file_vols, char *depart, char *destination);
#endif // RESERVATION.H INCLUDED
