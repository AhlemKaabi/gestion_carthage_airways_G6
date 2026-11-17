#ifndef OUTILS_H
#define OUTILS_H

#include <gtk/gtk.h>


void changer_page(GtkWidget *w, int page);


void changer_onglet(GtkWidget *w, char *nomNotebook, int onglet);


void afficher_page(GtkWidget *w, char *nomPage);


void afficher_message(GtkWidget *w, char *nomSucces, char *nomErreur,
                      char *texte, int succes);


void lire_texte(GtkWidget *w, char *nom, char *dest, int taille);
void ecrire_texte(GtkWidget *w, char *nom, char *texte);


void lire_combo(GtkWidget *w, char *nom, char *dest, int taille);
void choisir_combo(GtkWidget *w, char *nom, char *valeur);


int  lire_spin(GtkWidget *w, char *nom);
void ecrire_spin(GtkWidget *w, char *nom, int v);


int  lire_toggle(GtkWidget *w, char *nom);
void ecrire_toggle(GtkWidget *w, char *nom, int v);

#endif
