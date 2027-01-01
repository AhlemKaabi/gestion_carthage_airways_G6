/* vol.h - Module Gestion des vols : structure et prototypes */
#ifndef VOL_H
#define VOL_H

#include <gtk/gtk.h>
#include "commun.h"   /* le type Date */

#define FICHIER_VOLS      "../data/vols.txt"
#define FICHIER_VOLS_TMP  "../data/vols.tmp"
#define FICHIER_RECHERCHE "../data/vols_recherche.txt"
#define FICHIER_AVIONS_V  "../data/avions.txt"     /* module avions    */
#define FICHIER_AEROS_V   "../data/aeroports.txt"  /* module aeroports */

#define VOL_PROGRAMME 1
#define VOL_ANNULE    0
#define MAX_AVIONS    50

typedef struct { int h, m; } Heure;

typedef struct {
    char  numero[10];       /* cle unique, ex : CA101 */
    char  ville_dep[20];
    char  destination[20];
    Date  date;
    char  aero_dep[4];      /* code IATA */
    char  aero_arr[4];
    Heure depart, arrivee;
    int   duree;            /* en minutes, calculee */
    char  avion[10];        /* immatriculation, "-" si aucun */
    int   nb_passagers;
    float prix;             /* DT */
    int   statut;           /* VOL_PROGRAMME ou VOL_ANNULE */
    int   international;    /* 0 / 1 */
    int   repas;            /* 0 / 1 */
    int   bagage;           /* 0 / 1 */
} Vol;

/* Conversions et controles */
int  lire_date(const char *s, Date *d);      /* 1 si "jj/mm/aaaa" valide */
int  lire_heure(const char *s, Heure *h);    /* 1 si "hh:mm" valide */
int  calculer_duree(Heure dep, Heure arr);   /* minutes (<= 0 : incoherent) */
int  verifier_vol(Vol v, char *msg);         /* 1 si le vol est coherent */

/* CRUD : 1 ok, 0 refus (voir msg) */
int  ajouter_vol(const char *fichier, Vol v, char *msg);
int  modifier_vol(const char *fichier, Vol v, char *msg);
int  supprimer_vol(const char *fichier, const char *numero, char *msg);
int  chercher_vol(const char *fichier, const char *numero, Vol *v);
int  lire_vol(void *flux, Vol *v);           /* flux = FILE* ouvert */

/* Recherche : ecrit les vols trouves dans 'resultat', retourne leur nombre
   (-1 si erreur fichier). Un critere vide "" est ignore. */
int  filtrer_vols(const char *fichier, const char *resultat,
                  const char *dep, const char *dest, const char *date,
                  int seulement_programmes);

/* Fonction specifique : affectation d'un avion */
int  avion_utilisable(Vol v, const char *immat, char *msg);
int  avions_pour_vol(Vol v, char liste[][10], int max);
int  affecter_avion(const char *fichier, const char *numero,
                    const char *immat, char *msg);

/* ---------- Interface GTK ---------- */
void vols_actualiser(GtkWidget *w);     /* tableau admin + liste des avions */
void vols_ajouter(GtkWidget *w);
void vols_modifier(GtkWidget *w);
void vols_supprimer(GtkWidget *w);
void vols_affecter(GtkWidget *w);
void vols_vider(GtkWidget *w);
void vols_filtrer(GtkWidget *w);
void vols_reset(GtkWidget *w);
void vols_choisir(GtkWidget *tree, GtkTreePath *path);  /* double-clic */

void vols_rechercher(GtkWidget *w);     /* espace passager */
void vols_reset_recherche(GtkWidget *w);
void vols_details(GtkWidget *tree);
void vols_reserver(GtkWidget *w);

#endif
