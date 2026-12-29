#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"

#include "ecrans.h"
#include "outils.h"
#include "auth.h"
#include "reservation.h"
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
          ouvrir_reservations (w);                  /* module reservations (AL) */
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
  afficher_reservations (lookup_widget (GTK_WIDGET (button), "ALtreeviewAdminRes"), FICHIER_RESERVATIONS, "", "", "", "");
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

/* ==================== MODULE RESERVATIONS (AL) ==================== */

int classe_res = 0;             /* radio : 0 Economique, 1 Affaires, 2 Premiere */
int choix_res[3] = {0, 0, 0};   /* cases : repas, pmr, bagage */

/* Meme ordre que dans les listes de Glade, mais sans accents (pour le fichier) */
char classes_res[3][20] = {"Economique", "Affaires", "Premiere"};
char statuts_res[2][20] = {"Confirmee", "Annulee"};

/* Lire le formulaire admin dans *r. Retourne 0 si une liste n'est pas choisie. */
int lire_formulaire_reservation(GtkWidget *objet, Reservation *r)
{
  int classe, statut;

  classe = gtk_combo_box_get_active (GTK_COMBO_BOX (lookup_widget (objet, "ALcomboClasseRes")));
  statut = gtk_combo_box_get_active (GTK_COMBO_BOX (lookup_widget (objet, "ALcomboStatutRes")));

  /* rien de choisi : get_active donne -1 */
  if (classe == -1 || statut == -1)
    return 0;

  strcpy (r->classe, classes_res[classe]);
  strcpy (r->statut, statuts_res[statut]);

  strcpy (r->id_res, gtk_entry_get_text (GTK_ENTRY (lookup_widget (objet, "ALtextIdRes"))));
  strcpy (r->id_passager, gtk_entry_get_text (GTK_ENTRY (lookup_widget (objet, "ALtextIdPassagerRes"))));
  strcpy (r->num_vol, gtk_entry_get_text (GTK_ENTRY (lookup_widget (objet, "ALtextNumVolRes"))));
  strcpy (r->siege, gtk_entry_get_text (GTK_ENTRY (lookup_widget (objet, "ALtextSiegeRes"))));

  r->date_res.jour = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "ALspinJourRes")));
  r->date_res.mois = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "ALspinMoisRes")));
  r->date_res.annee = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (lookup_widget (objet, "ALspinAnneeRes")));

  r->repas = gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "ALcheckRepasRes")));
  r->pmr = gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "ALcheckPmrRes")));
  r->bagages = gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "ALcheckBagageRes")));
  return 1;
}


/* Ecrire un prix dans un label */
void afficher_prix(GtkWidget *objet, char *nomLabel, double prix)
{
  char texte[50];

  sprintf (texte, "%.3lf DT", prix);
  gtk_label_set_text (GTK_LABEL (lookup_widget (objet, nomLabel)), texte);
}


/* Appelee a la connexion d'un passager : ses listes, et rien de choisi */
void ouvrir_reservations(GtkWidget *objet)
{
  gtk_label_set_text (GTK_LABEL (lookup_widget (objet, "ALlabelVolChoisiValeur")), "aucun");
  gtk_label_set_text (GTK_LABEL (lookup_widget (objet, "ALlabelResSelectValeur")), "aucune");
  gtk_label_set_text (GTK_LABEL (lookup_widget (objet, "ALlabelMsgReserver")), "");
  gtk_label_set_text (GTK_LABEL (lookup_widget (objet, "ALlabelMsgMesRes")), "");
  afficher_prix (objet, "ALlabelPrixTotalReserver", 0);

  afficher_vols_res (lookup_widget (objet, "ALtreeviewVolsDispo"), FICHIER_VOLS_RES, "", "");
  afficher_reservations (lookup_widget (objet, "ALtreeviewMesRes"), FICHIER_RESERVATIONS, login_connecte (), "", "", "");
}


/* ---------------- Passager : onglet Reserver un vol ---------------- */

void
on_ALboutonFiltrerVolsDispo_clicked    (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *input1, *input2, *treeview;
  char depart[90], destination[90];

  input1 = lookup_widget (objet_graphique, "ALtextFiltreDepart");
  input2 = lookup_widget (objet_graphique, "ALtextFiltreDestination");
  treeview = lookup_widget (objet_graphique, "ALtreeviewVolsDispo");

  strcpy (depart, gtk_entry_get_text (GTK_ENTRY (input1)));
  strcpy (destination, gtk_entry_get_text (GTK_ENTRY (input2)));
  afficher_vols_res (treeview, FICHIER_VOLS_RES, depart, destination);
}


/* Double-clic : ecrire le numero du vol choisi dans le label */
void
on_ALtreeviewVolsDispo_row_activated   (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{
  GtkWidget *objet = GTK_WIDGET (treeview);
  GtkTreeModel *model;
  GtkTreeIter iter;
  gchar *num_vol;

  model = gtk_tree_view_get_model (treeview);
  if (gtk_tree_model_get_iter (model, &iter, path))
    {
      /* colonne 0 = numero du vol */
      gtk_tree_model_get (model, &iter, 0, &num_vol, -1);
      gtk_label_set_text (GTK_LABEL (lookup_widget (objet, "ALlabelVolChoisiValeur")), num_vol);
      gtk_label_set_text (GTK_LABEL (lookup_widget (objet, "ALlabelMsgReserver")), "");
      g_free (num_vol);
    }
}


void
on_ALradioEconomique_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    classe_res = 0;
}


void
on_ALradioAffaires_toggled             (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    classe_res = 1;
}


void
on_ALradioPremiere_toggled             (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    classe_res = 2;
}


void
on_ALcheckRepasReserver_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    choix_res[0] = 1;
  else
    choix_res[0] = 0;
}


void
on_ALcheckPmrReserver_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    choix_res[1] = 1;
  else
    choix_res[1] = 0;
}


void
on_ALcheckBagageReserver_toggled       (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (togglebutton)))
    choix_res[2] = 1;
  else
    choix_res[2] = 0;
}


void
on_ALboutonCalculerPrix_clicked        (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *label, *output;
  char num_vol[20];
  VolInfo v;
  double prix;

  label = lookup_widget (objet_graphique, "ALlabelVolChoisiValeur");
  output = lookup_widget (objet_graphique, "ALlabelMsgReserver");
  strcpy (num_vol, gtk_label_get_text (GTK_LABEL (label)));

  if (chercher_vol_res (FICHIER_VOLS_RES, num_vol, &v) == 0)
    gtk_label_set_text (GTK_LABEL (output), "Choisissez d'abord un vol (double-clic).");
  else
    {
      /* 0 = remise fidelite, a prendre du module passagers a l'integration */
      prix = calculer_prix_reservation (v.prix_base, classes_res[classe_res], choix_res[0], choix_res[2], 0);
      afficher_prix (objet_graphique, "ALlabelPrixTotalReserver", prix);
      gtk_label_set_text (GTK_LABEL (output), "");
    }
}


void
on_ALboutonConfirmerReservation_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *label, *input, *output, *treeview;
  char message[100];
  Reservation r;
  VolInfo v;

  label = lookup_widget (objet_graphique, "ALlabelVolChoisiValeur");
  input = lookup_widget (objet_graphique, "ALtextSiegeReserver");
  output = lookup_widget (objet_graphique, "ALlabelMsgReserver");
  treeview = lookup_widget (objet_graphique, "ALtreeviewMesRes");

  strcpy (r.num_vol, gtk_label_get_text (GTK_LABEL (label)));
  strcpy (r.siege, gtk_entry_get_text (GTK_ENTRY (input)));

  /* le reste n'est pas saisi par le passager */
  nouvel_id_res (FICHIER_RESERVATIONS, r.id_res);
  strcpy (r.id_passager, login_connecte ());
  r.date_res = aujourdhui_res ();
  strcpy (r.statut, "Confirmee");

  strcpy (r.classe, classes_res[classe_res]);
  r.repas = choix_res[0];
  r.pmr = choix_res[1];
  r.bagages = choix_res[2];

  if (chercher_vol_res (FICHIER_VOLS_RES, r.num_vol, &v) == 0)
    strcpy (message, "Choisissez d'abord un vol (double-clic).");
  else if (verifier_reservation (FICHIER_RESERVATIONS, r, message) == 1)
    {
      r.prix_total = calculer_prix_reservation (v.prix_base, r.classe, r.repas, r.bagages, 0);

      if (verifier_conflit_horaire (FICHIER_RESERVATIONS, FICHIER_VOLS_RES, r.id_passager, v) == 1)
        strcpy (message, "Conflit : vous avez deja un vol a cet horaire.");
      else if (ajouter_reservation (FICHIER_RESERVATIONS, r) == 1)
        {
          sprintf (message, "Reservation %s confirmee.", r.id_res);
          afficher_prix (objet_graphique, "ALlabelPrixTotalReserver", r.prix_total);
        }
      else
        strcpy (message, "Erreur d'acces au fichier.");
    }

  gtk_label_set_text (GTK_LABEL (output), message);
  afficher_reservations (treeview, FICHIER_RESERVATIONS, login_connecte (), "", "", "");
}


/* ---------------- Passager : onglet Mes reservations ---------------- */

/* Double-clic : ecrire l'ID de la reservation choisie dans le label */
void
on_ALtreeviewMesRes_row_activated      (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{
  GtkWidget *objet = GTK_WIDGET (treeview);
  GtkTreeModel *model;
  GtkTreeIter iter;
  gchar *id_res;

  model = gtk_tree_view_get_model (treeview);
  if (gtk_tree_model_get_iter (model, &iter, path))
    {
      /* colonne 0 = ID reservation */
      gtk_tree_model_get (model, &iter, 0, &id_res, -1);
      gtk_label_set_text (GTK_LABEL (lookup_widget (objet, "ALlabelResSelectValeur")), id_res);
      gtk_label_set_text (GTK_LABEL (lookup_widget (objet, "ALlabelMsgMesRes")), "");
      g_free (id_res);
    }
}


void
on_ALboutonModifierSiege_clicked       (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *label, *input, *output, *treeview;
  char id_res[20], message[100];
  Reservation r;

  label = lookup_widget (objet_graphique, "ALlabelResSelectValeur");
  input = lookup_widget (objet_graphique, "ALtextNouveauSiege");
  output = lookup_widget (objet_graphique, "ALlabelMsgMesRes");
  treeview = lookup_widget (objet_graphique, "ALtreeviewMesRes");

  strcpy (id_res, gtk_label_get_text (GTK_LABEL (label)));
  r = chercher_reservation (FICHIER_RESERVATIONS, id_res);

  if (strcmp (r.id_res, "-1") == 0)
    strcpy (message, "Choisissez d'abord une reservation (double-clic).");
  else if (strcmp (r.statut, "Annulee") == 0)
    strcpy (message, "Cette reservation est annulee.");
  else
    {
      strcpy (r.siege, gtk_entry_get_text (GTK_ENTRY (input)));
      if (verifier_reservation (FICHIER_RESERVATIONS, r, message) == 1)
        {
          modifier_siege_passager (FICHIER_RESERVATIONS, id_res, r.siege);
          strcpy (message, "Siege modifie avec succes.");
        }
    }

  gtk_label_set_text (GTK_LABEL (output), message);
  afficher_reservations (treeview, FICHIER_RESERVATIONS, login_connecte (), "", "", "");
}


void
on_ALboutonAnnulerRes_clicked          (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *label, *output, *treeview;
  char id_res[20], message[100];
  Reservation r;
  VolInfo v;
  double remboursement;

  label = lookup_widget (objet_graphique, "ALlabelResSelectValeur");
  output = lookup_widget (objet_graphique, "ALlabelMsgMesRes");
  treeview = lookup_widget (objet_graphique, "ALtreeviewMesRes");

  strcpy (id_res, gtk_label_get_text (GTK_LABEL (label)));
  r = chercher_reservation (FICHIER_RESERVATIONS, id_res);

  if (strcmp (r.id_res, "-1") == 0)
    strcpy (message, "Choisissez d'abord une reservation (double-clic).");
  else if (strcmp (r.statut, "Annulee") == 0)
    strcpy (message, "Cette reservation est deja annulee.");
  else if (chercher_vol_res (FICHIER_VOLS_RES, r.num_vol, &v) == 0)
    strcpy (message, "Vol introuvable : contactez l'administrateur.");
  else
    {
      /* 100 % avant 48 h, 50 % entre 24 h et 48 h, 0 % apres */
      remboursement = annuler_reservation_passager (FICHIER_RESERVATIONS, id_res, heures_avant_vol (v));
      sprintf (message, "Reservation annulee. Remboursement : %.3lf DT", remboursement);
    }

  gtk_label_set_text (GTK_LABEL (output), message);
  afficher_reservations (treeview, FICHIER_RESERVATIONS, login_connecte (), "", "", "");
}


void
on_ALboutonActualiserMesRes_clicked    (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *treeview;

  treeview = lookup_widget (objet_graphique, "ALtreeviewMesRes");
  gtk_label_set_text (GTK_LABEL (lookup_widget (objet_graphique, "ALlabelMsgMesRes")), "");
  afficher_reservations (treeview, FICHIER_RESERVATIONS, login_connecte (), "", "", "");
}


/* ---------------- Boutons de la page admin - Gestion des reservations - CRUD ---------------- */

void
on_ALboutonAjouterRes_clicked          (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *output, *treeview;
  Reservation r;
  VolInfo v;
  char message[100];

  output = lookup_widget (objet_graphique, "ALlabelMsgAdminRes");
  treeview = lookup_widget (objet_graphique, "ALtreeviewAdminRes");

  if (lire_formulaire_reservation (objet_graphique, &r) == 0)
    strcpy (message, "Choisissez la classe et le statut.");
  else if (chercher_vol_res (FICHIER_VOLS_RES, r.num_vol, &v) == 0)
    strcpy (message, "Ce numero de vol n'existe pas.");
  else if (verifier_reservation (FICHIER_RESERVATIONS, r, message) == 1)
    {
      r.prix_total = calculer_prix_reservation (v.prix_base, r.classe, r.repas, r.bagages, 0);

      if (verifier_conflit_horaire (FICHIER_RESERVATIONS, FICHIER_VOLS_RES, r.id_passager, v) == 1)
        strcpy (message, "Conflit : ce passager a deja un vol a cet horaire.");
      else if (ajouter_reservation (FICHIER_RESERVATIONS, r) == 1)
        {
          strcpy (message, "Reservation ajoutee avec succes.");
          afficher_prix (objet_graphique, "ALlabelPrixValeurRes", r.prix_total);
        }
      else
        strcpy (message, "Cet ID de reservation existe deja.");
    }

  gtk_label_set_text (GTK_LABEL (output), message);
  afficher_reservations (treeview, FICHIER_RESERVATIONS, "", "", "", "");
}


void
on_ALboutonModifierRes_clicked         (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *output, *treeview;
  Reservation r;
  VolInfo v;
  char message[100];

  output = lookup_widget (objet_graphique, "ALlabelMsgAdminRes");
  treeview = lookup_widget (objet_graphique, "ALtreeviewAdminRes");

  if (lire_formulaire_reservation (objet_graphique, &r) == 0)
    strcpy (message, "Choisissez la classe et le statut.");
  else if (chercher_vol_res (FICHIER_VOLS_RES, r.num_vol, &v) == 0)
    strcpy (message, "Ce numero de vol n'existe pas.");
  else if (verifier_reservation (FICHIER_RESERVATIONS, r, message) == 1)
    {
      r.prix_total = calculer_prix_reservation (v.prix_base, r.classe, r.repas, r.bagages, 0);

      if (modifier_reservation (FICHIER_RESERVATIONS, r.id_res, r) == 1)
        {
          strcpy (message, "Reservation modifiee avec succes.");
          afficher_prix (objet_graphique, "ALlabelPrixValeurRes", r.prix_total);
        }
      else
        strcpy (message, "Cet ID de reservation n'existe pas.");
    }

  gtk_label_set_text (GTK_LABEL (output), message);
  afficher_reservations (treeview, FICHIER_RESERVATIONS, "", "", "", "");
}


void
on_ALboutonSupprimerRes_clicked        (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *input, *output, *treeview;
  char id_res[20];

  input = lookup_widget (objet_graphique, "ALtextIdRes");
  output = lookup_widget (objet_graphique, "ALlabelMsgAdminRes");
  treeview = lookup_widget (objet_graphique, "ALtreeviewAdminRes");
  strcpy (id_res, gtk_entry_get_text (GTK_ENTRY (input)));

  if (supprimer_reservation (FICHIER_RESERVATIONS, id_res) == 1)
    gtk_label_set_text (GTK_LABEL (output), "Reservation supprimee.");
  else
    gtk_label_set_text (GTK_LABEL (output), "Cet ID de reservation n'existe pas.");

  afficher_reservations (treeview, FICHIER_RESERVATIONS, "", "", "", "");
}


void
on_ALboutonViderRes_clicked            (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet_graphique, "ALtextIdRes")), "");
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet_graphique, "ALtextIdPassagerRes")), "");
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet_graphique, "ALtextNumVolRes")), "");
  gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet_graphique, "ALtextSiegeRes")), "");

  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (objet_graphique, "ALcomboClasseRes")), -1);
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (objet_graphique, "ALcomboStatutRes")), -1);

  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet_graphique, "ALcheckRepasRes")), FALSE);
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet_graphique, "ALcheckPmrRes")), FALSE);
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet_graphique, "ALcheckBagageRes")), FALSE);

  gtk_label_set_text (GTK_LABEL (lookup_widget (objet_graphique, "ALlabelMsgAdminRes")), "");
  afficher_prix (objet_graphique, "ALlabelPrixValeurRes", 0);
}


/* Chercher selon 4 criteres ; un critere vide est ignore */
void
on_ALboutonRechercherRes_clicked       (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *input1, *input2, *combo1, *combo2, *treeview;
  char id_passager[50], num_vol[50], classe[20] = "", statut[20] = "";
  int i;

  input1 = lookup_widget (objet_graphique, "ALtextRechIdPassager");
  input2 = lookup_widget (objet_graphique, "ALtextRechNumVol");
  combo1 = lookup_widget (objet_graphique, "ALcomboRechClasse");
  combo2 = lookup_widget (objet_graphique, "ALcomboRechStatut");
  treeview = lookup_widget (objet_graphique, "ALtreeviewAdminRes");

  strcpy (id_passager, gtk_entry_get_text (GTK_ENTRY (input1)));
  strcpy (num_vol, gtk_entry_get_text (GTK_ENTRY (input2)));

  /* -1 = rien de choisi, 0 = "Toutes" / "Tous", donc les vraies valeurs commencent a 1 */
  i = gtk_combo_box_get_active (GTK_COMBO_BOX (combo1));
  if (i > 0)
    strcpy (classe, classes_res[i - 1]);

  i = gtk_combo_box_get_active (GTK_COMBO_BOX (combo2));
  if (i > 0)
    strcpy (statut, statuts_res[i - 1]);

  gtk_label_set_text (GTK_LABEL (lookup_widget (objet_graphique, "ALlabelMsgAdminRes")), "");
  afficher_reservations (treeview, FICHIER_RESERVATIONS, id_passager, num_vol, classe, statut);
}


void
on_ALboutonAfficherToutRes_clicked     (GtkWidget       *objet_graphique,
                                        gpointer         user_data)
{
  GtkWidget *treeview;

  treeview = lookup_widget (objet_graphique, "ALtreeviewAdminRes");
  afficher_reservations (treeview, FICHIER_RESERVATIONS, "", "", "", "");
}


/* Double-clic : remplir le formulaire avec la reservation choisie */
void
on_ALtreeviewAdminRes_row_activated    (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{
  GtkWidget *objet = GTK_WIDGET (treeview);
  GtkTreeModel *model;
  GtkTreeIter iter;
  gchar *id_res;
  Reservation r;
  int i;

  model = gtk_tree_view_get_model (treeview);
  if (gtk_tree_model_get_iter (model, &iter, path))
    {
      /* colonne 0 = ID reservation ; le reste vient du fichier */
      gtk_tree_model_get (model, &iter, 0, &id_res, -1);
      r = chercher_reservation (FICHIER_RESERVATIONS, id_res);
      g_free (id_res);
      if (strcmp (r.id_res, "-1") == 0)
        return;

      gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet, "ALtextIdRes")), r.id_res);
      gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet, "ALtextIdPassagerRes")), r.id_passager);
      gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet, "ALtextNumVolRes")), r.num_vol);
      gtk_entry_set_text (GTK_ENTRY (lookup_widget (objet, "ALtextSiegeRes")), r.siege);

      i = 0;
      while (i < 3 && strcmp (classes_res[i], r.classe) != 0)
        i++;
      gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (objet, "ALcomboClasseRes")), i);

      i = 0;
      while (i < 2 && strcmp (statuts_res[i], r.statut) != 0)
        i++;
      gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (objet, "ALcomboStatutRes")), i);

      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "ALspinJourRes")), r.date_res.jour);
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "ALspinMoisRes")), r.date_res.mois);
      gtk_spin_button_set_value (GTK_SPIN_BUTTON (lookup_widget (objet, "ALspinAnneeRes")), r.date_res.annee);

      gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "ALcheckRepasRes")), r.repas);
      gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "ALcheckPmrRes")), r.pmr);
      gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (lookup_widget (objet, "ALcheckBagageRes")), r.bagages > 0);

      afficher_prix (objet, "ALlabelPrixValeurRes", r.prix_total);
      gtk_label_set_text (GTK_LABEL (lookup_widget (objet, "ALlabelMsgAdminRes")), "");
    }
}
