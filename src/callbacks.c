#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "passager_ui.h"
#include "callbacks.h"
#include "interface.h"
#include "support.h"

#include "ecrans.h"
#include "outils.h"
#include "auth.h"
/* Ajoutez ici le .h de votre module (ex. #include "avion.h") */


/* ======================= PARTIE COMMUNE ============================
   Fenetre, Accueil, Connexion, Admin.
   Ne modifiez ces fonctions qu'apres accord du groupe.
   =================================================================== */

/* ---------------- Fenetre ---------------- */

void
on_COMwindowPrincipale_destroy         (GtkObject       *object,
                                        gpointer         user_data)
{
  gtk_main_quit ();            /* fermer la fenetre = quitter le programme */
}

/* ---------------- Accueil ---------------- */

void
on_COMboutonAccConnexion_clicked       (GtkButton       *button,
                                        gpointer         user_data)
{
  changer_page (GTK_WIDGET (button), PAGE_CONNEXION);
}


void
on_COMboutonSecQuitter_clicked         (GtkButton       *button,
                                        gpointer         user_data)
{
  gtk_main_quit ();
}

/* ---------------- Connexion ---------------- */

/* Ecrit "Connecte : <login>" dans le label d'en-tete d'un espace */
static void afficher_connecte (GtkWidget *w, char *nomLabel, char *login)
{
  char texte[40];
  sprintf (texte, "Connecté : %s", login);
  gtk_label_set_text (GTK_LABEL (lookup_widget (w, nomLabel)), texte);
}

void
on_COMboutonAccValiderConnexion_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  GtkWidget *labelErr = lookup_widget (w, "COMlabelErreurConnexion");
  char login[20], mdp[20], role[20];
  int res;

  lire_texte (w, "COMtextLogin", login, 20);
  lire_texte (w, "COMtextMdp", mdp, 20);

  if (strlen (login) == 0 || strlen (mdp) == 0)
    {
      gtk_label_set_text (GTK_LABEL (labelErr), "Saisissez le login et le mot de passe.");
      return;
    }

  res = verifier_login (FICHIER_UTILISATEURS, login, mdp, role);

  if (res == -1)
    gtk_label_set_text (GTK_LABEL (labelErr), "Fichier utilisateurs introuvable.");
  else if (res == 0)
    gtk_label_set_text (GTK_LABEL (labelErr), "Login ou mot de passe incorrect.");
  else
    {
      gtk_label_set_text (GTK_LABEL (labelErr), "");
      ecrire_texte (w, "COMtextMdp", "");          /* ne pas garder le mot de passe */

      memoriser_connexion (login, role);            /* qui est connecte ? */

      if (strcmp (role, "admin") == 0)
        changer_page (w, PAGE_ADMIN);
      else if (strcmp (role, "passager") == 0)
        {
          afficher_connecte (w, "COMlabelConnectePassager", login);
          changer_onglet (w, "COMnotebookPassager", ONGLET_PASSAGER_INFOS);
	  passagers_ouvrir_espace (w);
          changer_page (w, PAGE_PASSAGER);
        }
      else if (strcmp (role, "personnel") == 0)
        {
          afficher_connecte (w, "COMlabelConnectePersonnel", login);
          changer_onglet (w, "COMnotebookPersonnel", ONGLET_PERSONNEL_INFOS);
          changer_page (w, PAGE_PERSONNEL);
        }
      else
        gtk_label_set_text (GTK_LABEL (labelErr), "Role inconnu dans le fichier utilisateurs.");
    }
}


void
on_COMboutonSecRetour_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{
  changer_page (GTK_WIDGET (button), PAGE_ACCUEIL);
}

/* ---------------- Reseaux sociaux (en-tete) ---------------- */

void
on_COMboutonFacebook_clicked (GtkWidget *objet_graphique, gpointer user_data)
{
  system ("xdg-open https://www.facebook.com &");
}

void
on_COMboutonInstagram_clicked (GtkWidget *objet_graphique, gpointer user_data)
{
  system ("xdg-open https://www.instagram.com &");
}

void
on_COMboutonLinkedin_clicked (GtkWidget *objet_graphique, gpointer user_data)
{
  system ("xdg-open https://www.linkedin.com &");
}

/* ---------------- Espace Admin : un bouton par module ----------------
   Chaque bouton ouvre l'onglet "Gestion X" du module.
   Dans TOUS les espaces : le responsable du module peut ajouter UNE ligne
   dans SA fonction, avant changer_page (ex. recharger son treeview). */

void
on_COMboutonAdminPassagers_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{ passagers_ouvrir_gestion (GTK_WIDGET (button));

  changer_page (GTK_WIDGET (button), PAGE_GESTION_PASSAGERS);
}


void
on_COMboutonAdminVols_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{
  changer_page (GTK_WIDGET (button), PAGE_GESTION_VOLS);
}


void
on_COMboutonAdminReservations_clicked  (GtkButton       *button,
                                        gpointer         user_data)
{
  changer_page (GTK_WIDGET (button), PAGE_GESTION_RESERVATIONS);
}


void
on_COMboutonAdminPersonnel_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{
  changer_page (GTK_WIDGET (button), PAGE_GESTION_PERSONNEL);
}


void
on_COMboutonAdminAvions_clicked        (GtkButton       *button,
                                        gpointer         user_data)
{
  changer_page (GTK_WIDGET (button), PAGE_GESTION_AVIONS);
}


void
on_COMboutonAdminAeroports_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{
  changer_page (GTK_WIDGET (button), PAGE_GESTION_AEROPORTS);
}


/* ---------------- Deconnexion ----------------
   Les 3 boutons "Deconnexion" (Admin, Passager, Personnel) utilisent ce handler. */

void
on_COMboutonSecDeconnexion_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *w = GTK_WIDGET (button);

  ecrire_texte (w, "COMtextLogin", "");
  gtk_label_set_text (GTK_LABEL (lookup_widget (w, "COMlabelConnectePassager")), "");
  gtk_label_set_text (GTK_LABEL (lookup_widget (w, "COMlabelConnectePersonnel")), "");
  effacer_connexion ();
  changer_page (w, PAGE_ACCUEIL);
}


/* Bouton "Retour" des 6 onglets Gestion : revient a l'espace Admin. */

void
on_COMboutonSecRetourAdmin_clicked     (GtkButton       *button,
                                        gpointer         user_data)
{
  changer_page (GTK_WIDGET (button), PAGE_ADMIN);
}


/* ===================== FIN DE LA PARTIE COMMUNE =====================
   Glade ajoute les nouvelles fonctions vides ci-dessous, a la fin du
   fichier. Ecrivez le code de votre module dans VOS fichiers .c/.h
   et appelez-le depuis ces callbacks.
   =================================================================== */



void
on_WGgboutonAjouter_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_ajouter(w);
}

void
on_WGgboutonModifier_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_modifier(w);
}

void
on_WGgboutonSupprimer_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_supprimer(w);
}

void
on_WGgboutonVider_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_vider(w);
}

void
on_WGgboutonChercher_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_chercher(w);
}

void
on_WGgboutonReinit_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_reinitialiser(w);
}

void
on_WGgboutonTriAZ_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_trier(w, 1);
}

void
on_WGgboutonTriZA_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_trier(w, -1);
}

void
on_WGgboutonCalculer_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_calculer(w);
}

void
on_WGgboutonStats_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_statistiques(w);
}

void
on_WGboutonModifier_clicked (GtkButton *button, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (button);
  passagers_modifier_infos(w);
}

void
on_WGgtreeview_row_activated (GtkTreeView *treeview, GtkTreePath *path,
                              GtkTreeViewColumn *column, gpointer user_data)
{
  passagers_selectionner (GTK_WIDGET (treeview));
}

/* Seulement si vous avez ajoute ce signal */
void
on_WGgentryRecherche_changed (GtkEditable *editable, gpointer user_data)
{
  GtkWidget *w = GTK_WIDGET (editable);
  passagers_chercher(w);
}

/* Seulement si vous avez ajoute ce signal */
void
on_WGgcheckBloque_toggled (GtkToggleButton *togglebutton, gpointer user_data)
{
  GtkWidget *motif = lookup_widget (GTK_WIDGET (togglebutton), "WGgentryMotif");
  gtk_widget_set_sensitive (motif, gtk_toggle_button_get_active (togglebutton));
}



void
on_WGtreeviewVols_row_activated (GtkTreeView *treeview, GtkTreePath *path,
                                 GtkTreeViewColumn *column, gpointer user_data)
{
}

void
on_WGtreeviewVols_cursor_changed (GtkTreeView *treeview, gpointer user_data)
{
}

void
on_WGgtreeview_cursor_changed (GtkTreeView *treeview, gpointer user_data)
{
}
