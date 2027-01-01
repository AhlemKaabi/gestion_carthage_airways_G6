#ifndef AVION_H
#define AVION_H

#include <gtk/gtk.h>
#include "commun.h"   /* le type Date, commun au groupe */

#define FICHIER_AVIONS "../data/avions.txt"
#define FICHIER_TMP "../data/avion-tmp.txt"   /* fichier temporaire */
#define FICHIER_DISPO "../data/avions-dispo.txt"
#define FICHIER_VOLS_AV "../data/vols.txt"          /* module vols : lecture seule */
#define FICHIER_RES_AV  "../data/reservations.txt"  /* module reservations : lecture seule */

typedef struct {
    char immatriculation[10];   /* cle unique, ex : TS-IMB */
    char constructeur[20];
    char modele[20];
    int  capacite;              /* CapaciteMax de la fonction specifique */
    int  annee_service;
    int  type;                  /* 1 Regional, 2 Moyen-courrier, 3 Long-courrier */
    char etat[20];              /* Operationnel, En_Maintenance, Hors_service */
    char aeroport_attache[4];   /* code IATA, ex : TUN */
    int  wifi, divertissement, business;   /* 0 = non, 1 = oui */
    /* option 1 : suivi de maintenance */
    Date derniere_revision;
    Date prochaine_echeance;
    int  heures_vol;
} Avion;

/* --- CRUD sur le fichier --- */
int ajouter_avion(char *fichier, Avion a, char *message);                  /* 1 ok, 0 deja present, -1 fichier */
int modifier_avion(char *fichier, char *immat, Avion nouv); /* 1 ok, 0 introuvable, -1 fichier */
int supprimer_avion(char *fichier, char *immat);            /* 1 ok, 0 introuvable, -1 fichier */
int chercher_avion(char *fichier, char *immat, Avion *a);   /* 1 trouve, 0 sinon */

/* --- Controles de saisie : 1 si valide, sinon 0 + message --- */
int verifier_avion(Avion a, char *message);

/* --- Affichage dans la treeview (recherche "" = tous les avions) --- */
void afficher_avions(GtkWidget *liste, char *fichier, char *recherche);

/* --- Fonction specifique : disponibilite --- */
int places_disponibles(char *fichier, char *immat, int places_reservees); /* -1 introuvable */
int places_reservees_vol(char *num_vol);          /* reservations non annulees du vol */
int afficher_places_vols(GtkWidget *liste, Date d); /* d.jour = 0 : tous ; retourne le nb de vols */
int avion_a_un_vol(char *immat, Date d);           /* 1 si l'avion vole deja ce jour-la */

void avions_disponibles(char *fichier, Date d);

/* --- Chiffres : etat de la flotte (disque) --- */
void compter_etats(char *fichier, int nb[3]);   /* nb[0] op, nb[1] maint, nb[2] HS */
void dessiner_etats(GtkWidget *zone, int nb[3]);


#endif
