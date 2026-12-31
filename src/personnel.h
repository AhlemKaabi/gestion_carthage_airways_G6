#ifndef PERSONNEL_H
#define PERSONNEL_H

#include <gtk/gtk.h>
#include "commun.h"      /* structure Date, commune a l'equipe */

/* ---------- Fichiers (le programme se lance depuis src/) ---------- */
#define FICHIER_PERSONNEL     "../data/personnel.txt"
#define FICHIER_AFFECTATIONS  "../data/affectations.txt"
#define FICHIER_LICENCES      "../data/licences.txt"
#define FICHIER_VOLS_LECTURE  "../data/vols.txt"   /* module vols : LECTURE seulement */
#define FICHIER_TMP           "../data/tmp_personnel.txt"

/* ---------- Structures ---------- */
typedef struct {
    char matricule[20];   /* cle unique, ex. N0001 (= login du membre) */
    char nom[30];
    char prenom[30];
    char poste[20];       /* Pilote, Copilote, Chef_de_Cabine, Hotesse_/_Steward */
    char base[20];        /* code de l'aeroport, ex. TUN */
    char tel[20];
    char email[50];
    int  heures;          /* heures de vol effectuees */
    int  disponible;      /* 1 = disponible, 0 = indisponible */
    char adresse[60];
} Personnel;

typedef struct {
    char matricule[20];
    char num_vol[20];
    char etat[20];        /* Confirmee ou Annulee */
} Affectation;

typedef struct {
    char matricule[20];
    char type[30];
    Date expiration;
} Licence;

/* Les champs d'un vol dont mon module a besoin */
typedef struct {
    char num_vol[20];
    char depart[10], arrivee[10];
    char date_dep[12], heure_dep[8];
    char date_arr[12], heure_arr[8];
    char etat[20];        /* Programme ou Annule */
} VolPersonnel;

/* ---------- 1. Gestion des membres ---------- */
int  personnel_chercher(char matricule[], Personnel *p);      /* 1 trouve, 0 sinon */
int  personnel_valider(Personnel p, char msg[]);              /* 1 si saisie correcte */
int  personnel_ajouter(Personnel p);                          /* 1 ok, 0 existe deja, -1 erreur fichier */
int  personnel_modifier(Personnel p);                         /* 1 ok, 0 introuvable, -1 erreur fichier */
int  personnel_supprimer(char matricule[]);                   /* 1 ok, 0 introuvable, -1 erreur fichier */
void personnel_afficher(GtkWidget *liste, char texte[], char poste[],
                        char base[], int dispo_seulement);

/* ---------- 2. Affectations et planning ---------- */
int  personnel_vol_chercher(char num_vol[], VolPersonnel *v);
int  personnel_places_restantes(char num_vol[], char poste[]);
int  personnel_vol_compatible(VolPersonnel v, Personnel p, char msg[]);
int  personnel_affecter(char matricule[], char num_vol[], char msg[]);
void personnel_liberer_vol(char num_vol[]);   /* pour le module vols (annulation) */
void personnel_afficher_vols(GtkWidget *liste, Personnel p, char texte[], char date[]);
int  personnel_afficher_planning(GtkWidget *liste, char matricule[]);  /* nb de vols */

/* ---------- 3. Statistiques ---------- */
void personnel_totaux(int *nb, int *heures, int *taux);
int  personnel_taux_disponibilite(Personnel p);
void personnel_afficher_stat_membres(GtkWidget *liste);
void personnel_afficher_repartition(GtkWidget *liste);

/* ---------- 4. Licences ---------- */
int  personnel_date_valide(Date d);
int  personnel_jours_restants(Date d);        /* negatif si la date est passee */
int  personnel_enregistrer_licence(Licence l); /* 1 ok, 0 membre inconnu, -1 erreur fichier */
void personnel_afficher_licences(GtkWidget *liste, char texte[], char statut[]);
void personnel_compter_alertes(int *expirees, int *bientot);

/* ---------- Petits outils ---------- */
void personnel_nettoyer(char ch[]);     /* avant d'ecrire : espace -> _  et vide -> - */
void personnel_embellir(char ch[]);     /* avant d'afficher : _ -> espace et - -> vide */
void personnel_code_base(char ch[]);    /* "Monastir (MIR)" -> "MIR" */

#endif
