/* ck_personnel.c - Ce que font les boutons du module Personnel navigant.
   callbacks.c appelle ces fonctions (ck_...), qui :
     1. lisent les champs de la fenetre,
     2. appellent personnel.c pour lire ou ecrire les fichiers,
     3. affichent un message.
   w = le bouton clique : il permet de retrouver les autres widgets. */

#include <stdio.h>
#include <string.h>
#include <gtk/gtk.h>
#include "support.h"       /* lookup_widget */
#include "outils.h"        /* lire_texte, lire_combo... (equipe) */
#include "auth.h"          /* login_connecte (equipe) */
#include "personnel.h"
#include "ck_personnel.h"

/* ---------------- Petites fonctions d'aide ---------------- */

/* Ecrit un message dans un label : vert si succes = 1, rouge si succes = 0 */
static void pn_message (GtkWidget *w, char *nomLabel, char *texte, int succes)
{
  char ch[300];
  sprintf (ch, "<span foreground='%s'>%s</span>", succes ? "#1B7F3B" : "red", texte);
  gtk_label_set_markup (GTK_LABEL (lookup_widget (w, nomLabel)), ch);
}

/* Lit un filtre : "Toutes Bases", "Tous..." ou rien de choisi donnent "" */
static void pn_lire_filtre (GtkWidget *w, char *nomCombo, char *dest, int taille)
{
  lire_combo (w, nomCombo, dest, taille);
  if (strncmp (dest, "Tou", 3) == 0)
    strcpy (dest, "");
}

/* Selectionne la base "Monastir (MIR)" a partir de son code "MIR" */
static void pn_choisir_base (GtkWidget *w, char *nomCombo, char *code)
{
  GtkComboBox *cb = GTK_COMBO_BOX (lookup_widget (w, nomCombo));
  /* nombre de choix dans la liste deroulante */
  int n = gtk_tree_model_iter_n_children (gtk_combo_box_get_model (cb), NULL);
  char texte[50];
  int i = 0, trouve = 0;

  while (i < n && !trouve)
    {
      gtk_combo_box_set_active (cb, i);         /* on essaie le choix numero i */
      lire_combo (w, nomCombo, texte, 50);
      personnel_code_base (texte);
      if (strcmp (texte, code) == 0)
        trouve = 1;
      i++;
    }
  if (!trouve)
    gtk_combo_box_set_active (cb, -1);          /* -1 = rien de choisi */
}

/* Lit tout le formulaire admin et le met dans une structure */
static Personnel pn_lire_formulaire (GtkWidget *w)
{
  Personnel p;

  lire_texte (w, "CKEntryPNAdminId", p.matricule, 20);
  lire_texte (w, "CKEntryPNAdminNom", p.nom, 30);
  lire_texte (w, "CKEntryPNAdminPrenom", p.prenom, 30);
  lire_texte (w, "CKEntryPNAdminTel", p.tel, 20);
  lire_texte (w, "CKEntryPNAdminEmail", p.email, 50);
  lire_combo (w, "CKComboPNAdminFonction", p.poste, 20);
  lire_combo (w, "CKComboPNAdminBase", p.base, 20);
  p.heures = lire_spin (w, "CKSpinPNAdminHeures");
  p.disponible = lire_toggle (w, "CKRadioPNAdminDispoOui");
  strcpy (p.adresse, "-");            /* l'adresse est saisie par le membre */

  personnel_code_base (p.base);
  personnel_nettoyer (p.matricule);
  personnel_nettoyer (p.nom);
  personnel_nettoyer (p.prenom);
  personnel_nettoyer (p.tel);
  personnel_nettoyer (p.email);
  personnel_nettoyer (p.poste);
  personnel_nettoyer (p.base);
  return p;
}

static void pn_vider_formulaire (GtkWidget *w)
{
  ecrire_texte (w, "CKEntryPNAdminId", "");
  ecrire_texte (w, "CKEntryPNAdminNom", "");
  ecrire_texte (w, "CKEntryPNAdminPrenom", "");
  ecrire_texte (w, "CKEntryPNAdminTel", "");
  ecrire_texte (w, "CKEntryPNAdminEmail", "");
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (w, "CKComboPNAdminFonction")), 0);
  gtk_combo_box_set_active (GTK_COMBO_BOX (lookup_widget (w, "CKComboPNAdminBase")), 0);
  ecrire_spin (w, "CKSpinPNAdminHeures", 0);
  ecrire_toggle (w, "CKRadioPNAdminDispoOui", 1);
}

/* Reaffiche tous les membres dans le TreeView de l'admin */
static void pn_actualiser_liste (GtkWidget *w)
{
  personnel_afficher (lookup_widget (w, "CKTreeViewPNAdmin"), "", "", "", 0);
}

/* ---------------- ADMIN : onglet Gestion & Recherche ---------------- */

void ck_ajouter_membre (GtkWidget *w)
{
  Personnel p = pn_lire_formulaire (w);
  char msg[100];
  int res;

  if (!personnel_valider (p, msg))
    {
      pn_message (w, "CKLabelPNAdminMsg", msg, 0);
      return;
    }
  res = personnel_ajouter (p);
  if (res == 1)
    {
      pn_vider_formulaire (w);
      pn_actualiser_liste (w);
      pn_message (w, "CKLabelPNAdminMsg", "Membre ajoute.", 1);
    }
  else if (res == 0)
    pn_message (w, "CKLabelPNAdminMsg", "Cet ID existe deja.", 0);
  else
    pn_message (w, "CKLabelPNAdminMsg", "Erreur : fichier personnel.", 0);
}


void ck_modifier_membre (GtkWidget *w)
{
  Personnel p = pn_lire_formulaire (w);
  Personnel ancien;
  char msg[100];

  if (!personnel_valider (p, msg))
    {
      pn_message (w, "CKLabelPNAdminMsg", msg, 0);
      return;
    }
  if (!personnel_chercher (p.matricule, &ancien))
    {
      pn_message (w, "CKLabelPNAdminMsg", "Aucun membre avec cet ID.", 0);
      return;
    }
  strcpy (p.adresse, ancien.adresse);     /* garder l'adresse deja enregistree */

  if (personnel_modifier (p) == 1)
    {
      pn_actualiser_liste (w);
      pn_message (w, "CKLabelPNAdminMsg", "Membre modifie.", 1);
    }
  else
    pn_message (w, "CKLabelPNAdminMsg", "Erreur : fichier personnel.", 0);
}


void ck_supprimer_membre (GtkWidget *w)
{
  GtkWidget *dialog;
  Personnel p;
  char id[20];
  gint reponse;

  lire_texte (w, "CKEntryPNAdminId", id, 20);
  if (!personnel_chercher (id, &p))
    {
      pn_message (w, "CKLabelPNAdminMsg", "Aucun membre avec cet ID.", 0);
      return;
    }

  /* fenetre de confirmation Oui / Non */
  dialog = gtk_message_dialog_new (GTK_WINDOW (lookup_widget (w, "COMwindowPrincipale")),
                                   GTK_DIALOG_MODAL, GTK_MESSAGE_QUESTION,
                                   GTK_BUTTONS_NONE,
                                   "Voulez-vous vraiment supprimer le membre %s ?", id);
  /* boutons en francais (GTK_BUTTONS_YES_NO les affiche en anglais) */
  gtk_dialog_add_buttons (GTK_DIALOG (dialog),
                          "Non", GTK_RESPONSE_NO,
                          "Oui", GTK_RESPONSE_YES, NULL);
  reponse = gtk_dialog_run (GTK_DIALOG (dialog));
  gtk_widget_destroy (dialog);

  if (reponse == GTK_RESPONSE_YES)
    {
      if (personnel_supprimer (id) == 1)
        {
          pn_vider_formulaire (w);
          pn_actualiser_liste (w);
          pn_message (w, "CKLabelPNAdminMsg", "Membre supprime.", 1);
        }
      else
        pn_message (w, "CKLabelPNAdminMsg", "Erreur : fichier personnel.", 0);
    }
}


void ck_vider_champs (GtkWidget *w)
{
  pn_vider_formulaire (w);
  pn_message (w, "CKLabelPNAdminMsg", "", 1);
}


void ck_filtrer_membres (GtkWidget *w)
{
  char texte[50], poste[50], base[50];

  lire_texte (w, "CKEntryPNAdminRech", texte, 50);
  pn_lire_filtre (w, "CKComboPNAdminFiltreFonc", poste, 50);
  pn_lire_filtre (w, "CKComboPNAdminFiltreBase", base, 50);
  personnel_code_base (base);
  if (strcmp (poste, "") != 0)
    personnel_nettoyer (poste);

  personnel_afficher (lookup_widget (w, "CKTreeViewPNAdmin"), texte, poste, base,
                      lire_toggle (w, "CKCheckPNAdminDispoOnly"));
}


void ck_afficher_tous_membres (GtkWidget *w)
{
  pn_actualiser_liste (w);
}


/* Double-clic sur une ligne : le membre est recopie dans le formulaire */
void ck_selectionner_membre (GtkTreeView *treeview, GtkTreePath *path)
{
  GtkWidget *w = GTK_WIDGET (treeview);
  GtkTreeModel *model = gtk_tree_view_get_model (treeview);
  GtkTreeIter iter;
  gchar *id;
  Personnel p;

  if (gtk_tree_model_get_iter (model, &iter, path))
    {
      gtk_tree_model_get (model, &iter, 0, &id, -1);    /* colonne 0 = ID */
      if (personnel_chercher (id, &p))
        {
          personnel_embellir (p.nom);
          personnel_embellir (p.prenom);
          personnel_embellir (p.poste);
          ecrire_texte (w, "CKEntryPNAdminId", p.matricule);
          ecrire_texte (w, "CKEntryPNAdminNom", p.nom);
          ecrire_texte (w, "CKEntryPNAdminPrenom", p.prenom);
          ecrire_texte (w, "CKEntryPNAdminTel", p.tel);
          ecrire_texte (w, "CKEntryPNAdminEmail", p.email);
          choisir_combo (w, "CKComboPNAdminFonction", p.poste);
          pn_choisir_base (w, "CKComboPNAdminBase", p.base);
          ecrire_spin (w, "CKSpinPNAdminHeures", p.heures);
          if (p.disponible)
            ecrire_toggle (w, "CKRadioPNAdminDispoOui", 1);
          else
            ecrire_toggle (w, "CKRadioPNAdminDispoNon", 1);
        }
      g_free (id);
    }
}

/* ---------------- ADMIN : onglet Statistiques ---------------- */

void ck_actualiser_statistiques (GtkWidget *w)
{
  int nb, heures, taux;
  char ch[100];

  personnel_totaux (&nb, &heures, &taux);
  sprintf (ch, "Total membres : %d", nb);
  gtk_label_set_text (GTK_LABEL (lookup_widget (w, "CKLblStatTotalMem")), ch);
  sprintf (ch, "Total Heures de vol : %dh", heures);
  gtk_label_set_text (GTK_LABEL (lookup_widget (w, "CKLblStatTotalHeures")), ch);
  sprintf (ch, "Disponibilite globale : %d%%", taux);
  gtk_label_set_text (GTK_LABEL (lookup_widget (w, "CKLblStatTauxDispo")), ch);

  personnel_afficher_stat_membres (lookup_widget (w, "CKTreeViewStatMembresList"));
  personnel_afficher_repartition (lookup_widget (w, "CKTreeViewStatRepartList"));
}

/* ---------------- ADMIN : onglet Licences ---------------- */

/* Affiche toutes les licences et l'alerte d'expiration */
static void pn_actualiser_licences (GtkWidget *w)
{
  int expirees, bientot;
  char ch[150];

  personnel_afficher_licences (lookup_widget (w, "CKTreeViewLicences"), "", "");
  personnel_compter_alertes (&expirees, &bientot);
  if (expirees + bientot > 0)
    {
      sprintf (ch, "ALERTE : %d licence(s) expiree(s), %d expire(nt) dans 30 jours ou moins.",
               expirees, bientot);
      pn_message (w, "CKLblMsg", ch, 0);
    }
  else
    pn_message (w, "CKLblMsg", "Toutes les licences sont valides.", 1);
}


void ck_actualiser_licences (GtkWidget *w)
{
  pn_actualiser_licences (w);
}


void ck_filtrer_licences (GtkWidget *w)
{
  char texte[50], choix[50], statut[20] = "";

  lire_texte (w, "CKEntryLicRech", texte, 50);
  lire_combo (w, "CKComboLicstatut", choix, 50);

  /* strstr cherche un morceau de texte dans le choix du combo */
  if (strstr (choix, "ientot") != NULL)
    strcpy (statut, "Expire bientot");
  else if (strstr (choix, "xpir") != NULL)
    strcpy (statut, "Expiree");
  else if (strstr (choix, "alide") != NULL)
    strcpy (statut, "Valide");

  personnel_afficher_licences (lookup_widget (w, "CKTreeViewLicences"), texte, statut);
}


void ck_enregistrer_licence (GtkWidget *w)
{
  Licence l;
  int res;

  lire_texte (w, "CKEntryLicID", l.matricule, 20);
  lire_combo (w, "CKComboLicType", l.type, 30);
  l.expiration.jour = lire_spin (w, "CKSpinLicJour");
  l.expiration.mois = lire_spin (w, "CKSpinLicMois");
  l.expiration.annee = lire_spin (w, "CKSpinLicAnnee");

  if (strcmp (l.type, "") == 0)
    {
      pn_message (w, "CKLblMsg", "Choisissez un type de licence.", 0);
      return;
    }
  if (!personnel_date_valide (l.expiration))
    {
      pn_message (w, "CKLblMsg", "Cette date n'existe pas.", 0);
      return;
    }
  personnel_nettoyer (l.type);
  res = personnel_enregistrer_licence (l);
  if (res == 1)
    {
      pn_actualiser_licences (w);
      pn_message (w, "CKLblMsg", "Licence enregistree.", 1);
    }
  else if (res == 0)
    pn_message (w, "CKLblMsg", "Aucun membre avec cet ID.", 0);
  else
    pn_message (w, "CKLblMsg", "Erreur : fichier des licences.", 0);
}

/* ---------------- PERSONNEL : onglet Mes infos ---------------- */

/* Champ que le membre peut lire mais pas modifier */
static void pn_bloquer (GtkWidget *w, char *nom)
{
  gtk_editable_set_editable (GTK_EDITABLE (lookup_widget (w, nom)), FALSE);
}


void ck_charger_profil (GtkWidget *w)
{
  Personnel p;
  char ch[100];

  /* login_connecte() vient de auth.c : le login est le matricule */
  if (!personnel_chercher (login_connecte (), &p))
    {
      pn_message (w, "CKLblPNProfulMsg", "Membre introuvable dans personnel.txt.", 0);
      return;
    }
  personnel_embellir (p.nom);
  personnel_embellir (p.prenom);
  personnel_embellir (p.poste);
  personnel_embellir (p.adresse);

  sprintf (ch, "Membre connecte : %s %s", p.prenom, p.nom);
  gtk_label_set_text (GTK_LABEL (lookup_widget (w, "CKLblPNConnecte")), ch);
  ecrire_texte (w, "CKEntryPNProfilID", p.matricule);
  ecrire_texte (w, "CKEntryPNProfilNom", p.nom);
  ecrire_texte (w, "CKEntryPNProfilPrenom", p.prenom);
  ecrire_texte (w, "CKEntryPNProfilPosteFonc", p.poste);
  ecrire_texte (w, "CKEntryPNProfilBase", p.base);
  ecrire_texte (w, "CKEntryPNProfilTel", p.tel);
  ecrire_texte (w, "CKEntryPNProfilEmail", p.email);
  ecrire_texte (w, "CKEntryPNProfilAdresse", p.adresse);

  pn_message (w, "CKLblPNProfulMsg", "", 1);

  /* seul l'administrateur peut changer ces champs */
  pn_bloquer (w, "CKEntryPNProfilID");
  pn_bloquer (w, "CKEntryPNProfilNom");
  pn_bloquer (w, "CKEntryPNProfilPrenom");
  pn_bloquer (w, "CKEntryPNProfilPosteFonc");
  pn_bloquer (w, "CKEntryPNProfilBase");
}


void ck_modifier_profil (GtkWidget *w)
{
  Personnel p;
  char id[20], msg[100];

  /* les champs affiches doivent etre ceux du membre connecte */
  lire_texte (w, "CKEntryPNProfilID", id, 20);
  if (strcmp (id, login_connecte ()) != 0 || !personnel_chercher (id, &p))
    {
      pn_message (w, "CKLblPNProfulMsg", "Cliquez d'abord sur Actualiser mes infos.", 0);
      return;
    }
  /* p contient deja tout : on change seulement les 3 coordonnees */
  lire_texte (w, "CKEntryPNProfilTel", p.tel, 20);
  lire_texte (w, "CKEntryPNProfilEmail", p.email, 50);
  lire_texte (w, "CKEntryPNProfilAdresse", p.adresse, 60);
  personnel_nettoyer (p.tel);
  personnel_nettoyer (p.email);
  personnel_nettoyer (p.adresse);

  if (!personnel_valider (p, msg))
    pn_message (w, "CKLblPNProfulMsg", msg, 0);
  else if (personnel_modifier (p) == 1)
    pn_message (w, "CKLblPNProfulMsg", "Coordonnees mises a jour.", 1);
  else
    pn_message (w, "CKLblPNProfulMsg", "Erreur : fichier personnel.", 0);
}

/* ---------------- PERSONNEL : onglet Planning et affectations ---------------- */

/* Remplit les vols compatibles avec le poste du membre connecte */
static void pn_actualiser_vols (GtkWidget *w, char *texte, char *date)
{
  Personnel p;
  char ch[50];

  if (!personnel_chercher (login_connecte (), &p))
    {
      pn_message (w, "CKLblPNAffectMsg", "Membre introuvable dans personnel.txt.", 0);
      return;
    }
  personnel_afficher_vols (lookup_widget (w, "CKTreeViewVolsDispos"), p, texte, date);
  personnel_embellir (p.poste);
  sprintf (ch, "Poste : %s", p.poste);
  gtk_label_set_text (GTK_LABEL (lookup_widget (w, "CKLblPNPosteActif")), ch);
  if (!p.disponible)
    pn_message (w, "CKLblPNAffectMsg", "Vous etes declare indisponible.", 0);
  else
    pn_message (w, "CKLblPNAffectMsg", "", 1);
}

static void pn_actualiser_planning (GtkWidget *w)
{
  char ch[50];
  int n = personnel_afficher_planning (lookup_widget (w, "CKTreeViewPNMonPlanning"),
                                       login_connecte ());
  sprintf (ch, "Vols confirmes : %d", n);
  gtk_label_set_text (GTK_LABEL (lookup_widget (w, "CKLblPNTotalVols")), ch);
}


void ck_rechercher_vols (GtkWidget *w)
{
  char texte[50], date[20];

  lire_texte (w, "CKEntryPNVolRech", texte, 50);   /* numero, depart ou arrivee */
  lire_texte (w, "CKEntryVolDate", date, 20);      /* jj/mm/aaaa */
  pn_actualiser_vols (w, texte, date);
}


void ck_afficher_tous_vols (GtkWidget *w)
{
  pn_actualiser_vols (w, "", "");
}


void ck_affecter_vol (GtkWidget *w)
{
  GtkTreeView *liste = GTK_TREE_VIEW (lookup_widget (w, "CKTreeViewVolsDispos"));
  GtkTreeSelection *selection = gtk_tree_view_get_selection (liste);
  GtkTreeModel *model;
  GtkTreeIter iter;
  gchar *num_vol;
  char msg[100];
  int ok;

  if (!gtk_tree_selection_get_selected (selection, &model, &iter))
    {
      pn_message (w, "CKLblPNAffectMsg", "Selectionnez d'abord un vol.", 0);
      return;
    }
  gtk_tree_model_get (model, &iter, 0, &num_vol, -1);   /* colonne 0 = numero */
  ok = personnel_affecter (login_connecte (), num_vol, msg);
  g_free (num_vol);

  if (ok)
    {
      pn_actualiser_vols (w, "", "");
      pn_actualiser_planning (w);
    }
  pn_message (w, "CKLblPNAffectMsg", msg, ok);
}


void ck_actualiser_planning (GtkWidget *w)
{
  pn_actualiser_planning (w);
}
