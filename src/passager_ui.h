#ifndef PASSAGER_UI_H
#define PASSAGER_UI_H
#include <gtk/gtk.h>

void passagers_ouvrir_gestion(GtkWidget *w);
void passagers_ouvrir_espace(GtkWidget *w);
void passagers_ajouter(GtkWidget *w);
void passagers_modifier(GtkWidget *w);
void passagers_supprimer(GtkWidget *w);
void passagers_vider(GtkWidget *w);
void passagers_chercher(GtkWidget *w);
void passagers_reinitialiser(GtkWidget *w);
void passagers_trier(GtkWidget *w, int ordre);
void passagers_calculer(GtkWidget *w);
void passagers_statistiques(GtkWidget *w);
void passagers_selectionner(GtkWidget *w);      /* double-clic */
void passagers_modifier_infos(GtkWidget *w);    /* espace passager */
#endif
