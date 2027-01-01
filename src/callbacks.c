#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"

#include "ecrans.h"
#include "outils.h"
#include "auth.h"
#include "avion.h"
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
{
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
  afficher_avions (lookup_widget (GTK_WIDGET (button), "AKtreeviewAvions"), FICHIER_AVIONS, "");   // ADD THIS
  actualiser_chiffres (GTK_WIDGET (button));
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

/* ======================= MODULE AVIONS (AK) ======================= */
 
int type_avion = 1;             /* radio : 1 Regional, 2 Moyen, 3 Long */
int choix_avion[3] = {0, 0, 0}; /* cases : wifi, divertissement, business */
 
/* Lire le formulaire dans *a. Retourne 0 si une liste n'est pas choisie. */
int lire_formulaire_avion(GtkWidget *objet, Avion *a)
{
  GtkWidget *combo1, *combo2, *combo3;
 
  combo1 = lookup_widget (objet, "AKcomboboxConstructeur");
  combo2 = lookup_widget (objet, "AKcomboboxEtat");
  combo3 = lookup_widget (objet, "AKcomboboxAeroport");
 
  /* rien de choisi : get_active_text donne NULL et strcpy plante */
  if (gtk_combo_box_get_active (GTK_COMBO_BOX (combo1)) == -1
      || gtk_combo_box_get_active (GTK_COMBO_BOX (combo2)) == -1
      || gtk_combo_box_get_active (GTK_COMBO_BOX (combo3)) == -1)
    return 0;
 
  strcpy (a->constructeur, gtk_combo_box_get_active_text (GTK_COMBO_BOX (combo1)));
  strcpy (a->etat, gtk_combo_box_get_active_text (GTK_COMBO_BOX (combo2)));
  strcpy (a->aeroport_attache, gtk_combo_box_get_active_text (GTK_COMBO_BOX (combo3)));
 
  strcpy (a->immatriculation, gtk_entry_get_text (GTK_ENTRY (lookup_widget (objet, "AKtextImmatriculation"))));
  strcpy (a->modele, gtk_entry_get_text (GTK_ENTRY (lookup_widget (objet, "AKtextModele"))));
 
  a->capacite = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonCapacite")));
  a->annee_service = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonAnnee")));
  a->heures_vol = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonHeuresVol")));
 
  a->derniere_revision.jour = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonRevJour")));
  a->derniere_revision.mois = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonRevMois")));
  a->derniere_revision.annee = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonRevAnnee")));
 
  a->prochaine_echeance.jour = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonEchJour")));
  a->prochaine_echeance.mois = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonEchMois")));
  a->prochaine_echeance.annee = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonEchAnnee")));
 
  a->type = type_avion;
  a->wifi = choix_avion[0];
  a->divertissement = choix_avion[1];
  a->business = choix_avion[2];
  return 1;
}
 
 
/* ---------------- Radio et cases a cocher ---------------- */
 
void
on_AKradioRegional_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    type_avion = 1;
}
 
 
void
on_AKradioMoyen_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    type_avion = 2;
}
 
 
void
on_AKradioLong_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    type_avion = 3;
}
 
 
void
on_AKcheckWifi_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    choix_avion[0] = 1;
  else
    choix_avion[0] = 0;
}
 
 
void
on_AKcheckDivertissement_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    choix_avion[1] = 1;
  else
    choix_avion[1] = 0;
}
 
 
void
on_AKcheckBusiness_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    choix_avion[2] = 1;
  else
    choix_avion[2] = 0;
}
 
 
/* ---------------- Boutons de la page admin - Gestion des avions - CRUD ---------------- */
 
void
on_AKboutonAccAjouterAvion_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *treeview;
  Avion a;
  char message[100];
  int res = 0;
 
  treeview = lookup_widget (objet_graphique, "AKtreeviewAvions");
 
  if (lire_formulaire_avion (objet_graphique, &a) == 0)
    strcpy (message, "Choisissez constructeur, etat et aeroport.");
  else
    res = ajouter_avion (FICHIER_AVIONS, a, message);
 
  afficher_message (objet_graphique, "AKlabelSuccesAvions", "AKlabelErreurAvions", message, res == 1);
  afficher_avions (treeview, FICHIER_AVIONS, "");
  actualiser_chiffres (objet_graphique);
}
 
 
void
on_AKboutonModifierAvion_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *treeview;
  Avion a;
  char message[100];
  int res = 0;
 
  treeview = lookup_widget (objet_graphique, "AKtreeviewAvions");
 
  if (lire_formulaire_avion (objet_graphique, &a) == 0)
    strcpy (message, "Choisissez constructeur, etat et aeroport.");
  else if (verifier_avion (a, message) == 1)
    {
      res = modifier_avion (FICHIER_AVIONS, a.immatriculation, a);
      if (res == 1)
        strcpy (message, "Avion modifie avec succes.");
      else
        strcpy (message, "Cette immatriculation n'existe pas.");
    }
 
  afficher_message (objet_graphique, "AKlabelSuccesAvions", "AKlabelErreurAvions", message, res == 1);
  afficher_avions (treeview, FICHIER_AVIONS, "");
  actualiser_chiffres (objet_graphique);
}
 
 
void
on_AKboutonSupprimerAvion_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *input, *treeview;
  char immat[10];
 
  input = lookup_widget (objet_graphique, "AKtextImmatriculation");
  treeview = lookup_widget (objet_graphique, "AKtreeviewAvions");
  strcpy (immat, gtk_entry_get_text (GTK_ENTRY (input)));
 
  if (supprimer_avion (FICHIER_AVIONS, immat) == 1)
    afficher_message (objet_graphique, "AKlabelSuccesAvions", "AKlabelErreurAvions", "Avion supprime.", 1);
  else
    afficher_message (objet_graphique, "AKlabelSuccesAvions", "AKlabelErreurAvions", "Cette immatriculation n'existe pas.", 0);
 
  afficher_avions (treeview, FICHIER_AVIONS, "");
  actualiser_chiffres (objet_graphique);
}
 
 
void
on_AKboutonSecViderAvion_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet_graphique, "AKtextImmatriculation")), "");
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet_graphique, "AKtextModele")), "");
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet_graphique, "AKtextRechercheAvion")), "");
 
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (objet_graphique, "AKcomboboxConstructeur")), -1);
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (objet_graphique, "AKcomboboxEtat")), -1);
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (objet_graphique, "AKcomboboxAeroport")), -1);
 
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet_graphique, "AKradioRegional")), TRUE);
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet_graphique, "AKcheckWifi")), FALSE);
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet_graphique, "AKcheckDivertissement")), FALSE);
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet_graphique, "AKcheckBusiness")), FALSE);
 
  afficher_message (objet_graphique, "AKlabelSuccesAvions", "AKlabelErreurAvions", "", 1);
  afficher_avions (lookup_widget (objet_graphique, "AKtreeviewAvions"), FICHIER_AVIONS, "");
}
 
 
void
on_AKboutonRechercherAvion_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *input, *treeview;
  char recherche[30];
 
  input = lookup_widget (objet_graphique, "AKtextRechercheAvion");
  treeview = lookup_widget (objet_graphique, "AKtreeviewAvions");
 
  strcpy (recherche, gtk_entry_get_text (GTK_ENTRY (input)));
  afficher_message (objet_graphique, "AKlabelSuccesAvions", "AKlabelErreurAvions", "", 1);
  afficher_avions (treeview, FICHIER_AVIONS, recherche);
}
 
 
/* Double-clic : remplir le formulaire avec l'avion choisi */
void
on_AKtreeviewAvions_row_activated      (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{
  GtkWidget *objet = GTK_WIDGET (treeview);
  GtkTreeModel *model;
  GtkTreeIter iter;
  gchar *immat;
  Avion a;
  char constructeurs[4][20] = {"Airbus", "Boeing", "ATR", "Embraer"};
  char etats[3][20] = {"Operationnel", "En_Maintenance", "Hors_service"};
  char aeroports[6][4] = {"TUN", "DJE", "MIR", "SFA", "NBE", "TOE"};
  int i;
 
  model = gtk_tree_view_get_model (treeview);
  if (gtk_tree_model_get_iter (model, &iter, path))
    {
      /* colonne 0 = immatriculation ; le reste vient du fichier */
      gtk_tree_model_get (model, &iter, 0, &immat, -1);
      if (chercher_avion (FICHIER_AVIONS, immat, &a) == 0)
        return;
 
      gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet, "AKtextImmatriculation")), a.immatriculation);
      gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet, "AKtextModele")), a.modele);
 
      i = 0;
      while (i < 4 && strcmp (constructeurs[i], a.constructeur) != 0)
        i++;
      gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (objet, "AKcomboboxConstructeur")), i);
 
      i = 0;
      while (i < 3 && strcmp (etats[i], a.etat) != 0)
        i++;
      gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (objet, "AKcomboboxEtat")), i);
 
      i = 0;
      while (i < 6 && strcmp (aeroports[i], a.aeroport_attache) != 0)
        i++;
      gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (objet, "AKcomboboxAeroport")), i);
 
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonCapacite")), a.capacite);
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonAnnee")), a.annee_service);
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonHeuresVol")), a.heures_vol);
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonRevJour")), a.derniere_revision.jour);
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonRevMois")), a.derniere_revision.mois);
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonRevAnnee")), a.derniere_revision.annee);
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonEchJour")), a.prochaine_echeance.jour);
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonEchMois")), a.prochaine_echeance.mois);
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "AKspinbuttonEchAnnee")), a.prochaine_echeance.annee);
 
      if (a.type == 1)
        gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "AKradioRegional")), TRUE);
      else if (a.type == 2)
        gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "AKradioMoyen")), TRUE);
      else
        gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "AKradioLong")), TRUE);
 
      gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "AKcheckWifi")), a.wifi);
      gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "AKcheckDivertissement")), a.divertissement);
      gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "AKcheckBusiness")), a.business);
    }
}
 
 
/* ---------------- Personnel navigant : onglet Avions ---------------- */
 
void
on_AKbuttonRechercherPN_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *input, *treeview;
  char immat[10];
 
  input = lookup_widget (objet_graphique, "AKentryImmatPN");
  treeview = lookup_widget (objet_graphique, "AKtreeviewAvionsPN");
 
  strcpy (immat, gtk_entry_get_text (GTK_ENTRY (input)));
  afficher_avions (treeview, FICHIER_AVIONS, immat);
}
 
 
void
on_AKbuttonAfficherToutPN_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *treeview;
 
  treeview = lookup_widget (objet_graphique, "AKtreeviewAvionsPN");
  afficher_avions (treeview, FICHIER_AVIONS, "");
}



void
on_AKboutonAvionsDisponibles_clicked   (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *jour, *mois, *annee, *treeview;
  Date d;

  jour = lookup_widget (objet_graphique, "AKspinbuttonVolJour");
  mois = lookup_widget (objet_graphique, "AKspinbuttonVolMois");
  annee = lookup_widget (objet_graphique, "AKspinbuttonVolAnnee");
  treeview = lookup_widget (objet_graphique, "AKtreeviewDispo");

  d.jour = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (jour));
  d.mois = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (mois));
  d.annee = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (annee));

  avions_disponibles (FICHIER_AVIONS, d);
  afficher_avions (treeview, FICHIER_DISPO, "");
}


/* ---------------- Onglet Chiffres : places par vol ---------------- */

/* Rechercher : les vols de la date choisie */
void
on_AKboutonRechercherPlaces_clicked    (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  Date d;
  int n;
  char texte[30];

  d.jour = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet_graphique, "AKspinbuttonPlacesJour")));
  d.mois = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet_graphique, "AKspinbuttonPlacesMois")));
  d.annee = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet_graphique, "AKspinbuttonPlacesAnnee")));

  n = afficher_places_vols (lookup_widget (objet_graphique, "AKtreeviewPlaces"), d);
  sprintf (texte, "%d vol(s)", n);
  gtk_label_set_text (GTK_LABEL (lookup_widget (objet_graphique, "AKlabelNbVols")), texte);
}


/* Tous les vols : jour = 0 veut dire "pas de filtre sur la date" */
void
on_AKboutonSecTousVols_clicked         (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  Date d;
  int n;
  char texte[30];

  d.jour = 0;
  d.mois = 0;
  d.annee = 0;

  n = afficher_places_vols (lookup_widget (objet_graphique, "AKtreeviewPlaces"), d);
  sprintf (texte, "%d vol(s)", n);
  gtk_label_set_text (GTK_LABEL (lookup_widget (objet_graphique, "AKlabelNbVols")), texte);
}


/* ---------------- Onglet Chiffres : etat de la flotte ---------------- */

/* Met a jour les 4 labels (un carre de la couleur de sa part du disque)
   et redessine le disque. */
void
actualiser_chiffres (GtkWidget *objet_graphique)
{
  int nb[3];
  char texte[120];

  compter_etats (FICHIER_AVIONS, nb);

  sprintf (texte, "<span foreground=\"#2ECC70\">\xe2\x96\xa0</span> Operationnels : %d", nb[0]);
  gtk_label_set_markup (GTK_LABEL (lookup_widget (objet_graphique, "AKlabelNbOperationnel")), texte);
  sprintf (texte, "<span foreground=\"#F5B300\">\xe2\x96\xa0</span> En maintenance : %d", nb[1]);
  gtk_label_set_markup (GTK_LABEL (lookup_widget (objet_graphique, "AKlabelNbMaintenance")), texte);
  sprintf (texte, "<span foreground=\"#BF382B\">\xe2\x96\xa0</span> Hors service : %d", nb[2]);
  gtk_label_set_markup (GTK_LABEL (lookup_widget (objet_graphique, "AKlabelNbHorsService")), texte);
  sprintf (texte, "<b>Total : %d</b>", nb[0] + nb[1] + nb[2]);
  gtk_label_set_markup (GTK_LABEL (lookup_widget (objet_graphique, "AKlabelNbTotal")), texte);

  gtk_widget_queue_draw (lookup_widget (objet_graphique, "AKdrawingareaEtat"));
}


/* Clic sur un onglet de la page avions : page 1 = Chiffres -> on met a jour */
void
on_AKnotebookAvions_switch_page        (GtkWidget       *objet_graphique,
                                        GtkNotebookPage *page,
                                        guint            page_num,
                                        gpointer         user_data)
{
  if (page_num == 1)
    actualiser_chiffres (objet_graphique);
}


/* GTK appelle ce callback chaque fois que le disque doit etre dessine */
gboolean
on_AKdrawingareaEtat_expose_event      (GtkWidget       *objet_graphique,
                                        GdkEventExpose  *event,
                                        gpointer         user_data)
{
  int nb[3];

  compter_etats (FICHIER_AVIONS, nb);
  dessiner_etats (objet_graphique, nb);
  return FALSE;
}
