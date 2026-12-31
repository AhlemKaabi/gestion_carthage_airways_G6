#ifndef CK_PERSONNEL_H
#define CK_PERSONNEL_H

#include <gtk/gtk.h>

/* Une fonction par bouton. Appelees depuis callbacks.c */
void ck_ajouter_membre (GtkWidget *w);
void ck_modifier_membre (GtkWidget *w);
void ck_supprimer_membre (GtkWidget *w);
void ck_vider_champs (GtkWidget *w);
void ck_filtrer_membres (GtkWidget *w);
void ck_afficher_tous_membres (GtkWidget *w);
void ck_selectionner_membre (GtkTreeView *treeview, GtkTreePath *path);
void ck_actualiser_statistiques (GtkWidget *w);
void ck_actualiser_licences (GtkWidget *w);
void ck_filtrer_licences (GtkWidget *w);
void ck_enregistrer_licence (GtkWidget *w);
void ck_charger_profil (GtkWidget *w);
void ck_modifier_profil (GtkWidget *w);
void ck_rechercher_vols (GtkWidget *w);
void ck_afficher_tous_vols (GtkWidget *w);
void ck_affecter_vol (GtkWidget *w);
void ck_actualiser_planning (GtkWidget *w);

#endif
