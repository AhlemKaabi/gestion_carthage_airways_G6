#include <stdio.h>
#include <string.h>
#include "passager.h"
#include "passager_ui.h"
#include "support.h"
#include "outils.h"    /* fonctions GTK communes du groupe */
#include "auth.h"      /* login_connecte() */

#define FICHIER     "../data/passagers.txt"
#define FNAT        "../data/nationalites.txt"
#define FHISTORIQUE "../data/historique_passagers.txt"

enum { C_COCHE, C_ID, C_CIN, C_NOM, C_PRENOM, C_AGE, C_NAT, C_TEL, C_POINTS, C_NIVEAU, C_STATUT, NB_COL };

static char id_courant[8] = "";    /* passager en cours de modification */
static int  ordre_tri = 0;
static int  edition = 0;           /* espace passager : mode modification */

static void set_label(GtkWidget *w, char *nom, const char *v)
{
    gtk_label_set_text(GTK_LABEL(lookup_widget(w, nom)), v);
}

static const char *texte(GtkWidget *w, char *nom)
{
    return gtk_entry_get_text(GTK_ENTRY(lookup_widget(w, nom)));
}

static void message(GtkMessageType type, const char *msg)
{
    GtkWidget *d = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, type, GTK_BUTTONS_OK, "%s", msg);
    gtk_dialog_run(GTK_DIALOG(d));
    gtk_widget_destroy(d);
}

/* Message dans les labels vert / rouge, comme les autres modules (outils.c) */
static void message_admin(GtkWidget *w, const char *texte, int succes)
{
    afficher_message(w, "WGglabelSuccesPassagers", "WGglabelErreurPassagers", (char *)texte, succes);
}

static void message_infos(GtkWidget *w, const char *texte, int succes)
{
    afficher_message(w, "WGlabelSuccesInfos", "WGlabelErreurInfos", (char *)texte, succes);
}

static int confirmer(const char *msg)
{
    GtkWidget *d = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_QUESTION,
                                          GTK_BUTTONS_NONE, "%s", msg);
    int r;
    gtk_dialog_add_buttons(GTK_DIALOG(d), "Non", GTK_RESPONSE_NO, "Oui", GTK_RESPONSE_YES, NULL);
    r = gtk_dialog_run(GTK_DIALOG(d));
    gtk_widget_destroy(d);
    return r == GTK_RESPONSE_YES;
}


    static void remplir_combo(GtkWidget *w)
{
    GtkComboBox *c;
    GtkWidget *widget;
    char ligne[31];
    FILE *f;

    /* Rechercher le ComboBox */
    widget = lookup_widget(w, "WGgcomboNationalite");

    if (widget == NULL) {
        printf("ERREUR : ComboBox introuvable !\n");
        return;
    }

    c = GTK_COMBO_BOX(widget);

    printf("ComboBox trouve !\n");
    printf("Sensitive : %d\n",
           gtk_widget_get_sensitive(GTK_WIDGET(c)));
    printf("Visible : %d\n",
           GTK_WIDGET_VISIBLE(GTK_WIDGET(c)));

    if (g_object_get_data(G_OBJECT(c), "rempli"))
        return;

    f = fopen(FNAT, "r");

    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir %s\n", FNAT);
        return;
    }

    while (fscanf(f, " %30[^\n]", ligne) == 1) {
        gtk_combo_box_append_text(c, g_strchomp(ligne));
    }

    fclose(f);

    g_object_set_data(G_OBJECT(c), "rempli", GINT_TO_POINTER(1));
}

static void on_coche(GtkCellRendererToggle *r, gchar *chemin, GtkListStore *s)
{
    GtkTreeIter it;
    gboolean v;
    gtk_tree_model_get_iter_from_string(GTK_TREE_MODEL(s), &it, chemin);
    gtk_tree_model_get(GTK_TREE_MODEL(s), &it, C_COCHE, &v, -1);
    gtk_list_store_set(s, &it, C_COCHE, !v, -1);
}

static void creer_treeview(GtkTreeView *tv)
{
    const char *titres[] = {"", "ID", "CIN", "Nom", "Prenom", "Age", "Nationalite", "Tel", "Points", "Niveau", "Statut"};
    GtkListStore *s;
    GtkCellRenderer *r;
    int i;
    if (gtk_tree_view_get_column(tv, 0) != NULL) return;     /* deja cree */
    s = gtk_list_store_new(NB_COL, G_TYPE_BOOLEAN, G_TYPE_STRING, G_TYPE_STRING,
        G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING,
        G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    r = gtk_cell_renderer_toggle_new();
    g_signal_connect(r, "toggled", G_CALLBACK(on_coche), s);
    gtk_tree_view_insert_column_with_attributes(tv, -1, titres[0], r, "active", C_COCHE, NULL);
    for (i = 1; i < NB_COL; i++)
        gtk_tree_view_insert_column_with_attributes(tv, -1, titres[i],
            gtk_cell_renderer_text_new(), "text", i, NULL);
    gtk_tree_view_set_model(tv, GTK_TREE_MODEL(s));
    g_object_unref(s);
}

static void afficher(GtkWidget *w)
{
    static Passager t[MAX_PASSAGERS];
    GtkTreeView *tv = GTK_TREE_VIEW(lookup_widget(w, "WGgtreeview"));
    GtkListStore *s = GTK_LIST_STORE(gtk_tree_view_get_model(tv));
    GtkTreeIter it;
    const char *cle = texte(w, "WGgentryRecherche");
    int i, vus = 0, n = charger_passagers(FICHIER, t, MAX_PASSAGERS);
    char total[64];

    if (ordre_tri) trier_par_nom(t, n, ordre_tri);
    gtk_list_store_clear(s);
    for (i = 0; i < n; i++) {
        if (!correspond(t[i], cle)) continue;
        gtk_list_store_append(s, &it);
        gtk_list_store_set(s, &it, C_COCHE, FALSE, C_ID, t[i].id, C_CIN, t[i].cin,
            C_NOM, t[i].nom, C_PRENOM, t[i].prenom, C_AGE, calculer_age(t[i].naissance),
            C_NAT, t[i].nationalite, C_TEL, t[i].tel, C_POINTS, t[i].points,
            C_NIVEAU, niveau_fidelite(t[i].points),
            C_STATUT, t[i].bloque ? "Bloque" : "Actif", -1);
        vus++;
    }
    g_snprintf(total, sizeof total, "%d passager(s) affiche(s) sur %d", vus, n);
    set_label(w, "WGglabelTotal", total);
}

static int id_selectionne(GtkWidget *w, char id[8])
{
    GtkTreeSelection *sel = gtk_tree_view_get_selection(
        GTK_TREE_VIEW(lookup_widget(w, "WGgtreeview")));
    GtkTreeModel *m;
    GtkTreeIter it;
    gchar *s;
    if (!gtk_tree_selection_get_selected(sel, &m, &it)) return 0;
    gtk_tree_model_get(m, &it, C_ID, &s, -1);
    g_strlcpy(id, s, 8);
    g_free(s);
    return 1;
}

void passagers_vider(GtkWidget *w)
{
    char *champs[] = {"WGgentryCin", "WGgentryNom", "WGgentryPrenom", "WGgentryTel",
                      "WGgentryEmail", "WGgentryAdresse", "WGgentryMotif"};
    char id[8], txt[32];
    int i;
    id_courant[0] = '\0';
    generer_id(FICHIER, id);
    g_snprintf(txt, sizeof txt, "%s (automatique)", id);
    set_label(w, "WGglabelId", txt);
    for (i = 0; i < 7; i++) ecrire_texte(w, champs[i], "");
    ecrire_spin(w, "WGgspinJour", 1);
    ecrire_spin(w, "WGgspinMois", 1);
    ecrire_spin(w, "WGgspinAnnee", 2000);
    ecrire_toggle(w, "WGgradioHomme", 1);
    ecrire_toggle(w, "WGgcheckNews", 0);
    ecrire_toggle(w, "WGgcheckAssist", 0);
    ecrire_toggle(w, "WGgcheckBloque", 0);
    gtk_combo_box_set_active(GTK_COMBO_BOX(lookup_widget(w, "WGgcomboNationalite")), -1);
}

static void bornes(GtkWidget *w, char *nom, double min, double max)
{
    GtkSpinButton *s = GTK_SPIN_BUTTON(lookup_widget(w, nom));
    gtk_spin_button_set_range(s, min, max);
    gtk_spin_button_set_increments(s, 1, 10);
}

void passagers_ouvrir_gestion(GtkWidget *w)
{
    remplir_combo(w);
    creer_treeview(GTK_TREE_VIEW(lookup_widget(w, "WGgtreeview")));
    bornes(w, "WGgspinJour", 1, 31);
    bornes(w, "WGgspinMois", 1, 12);
    bornes(w, "WGgspinAnnee", 1900, 2027);
    bornes(w, "WGgspinMontant", 0, 100000);
    gtk_spin_button_set_digits(GTK_SPIN_BUTTON(lookup_widget(w, "WGgspinMontant")), 2);
    passagers_vider(w);
    afficher(w);
    message_admin(w, "", 1);                 /* pas d'ancien message */
}

static Passager lire_formulaire(GtkWidget *w)
{
    Passager p;
    memset(&p, 0, sizeof p);
    if (strlen(texte(w, "WGgentryCin")) == 8) lire_texte(w, "WGgentryCin", p.cin, sizeof p.cin);
    lire_texte(w, "WGgentryNom", p.nom, sizeof p.nom);
    lire_texte(w, "WGgentryPrenom", p.prenom, sizeof p.prenom);
    p.naissance.jour = lire_spin(w, "WGgspinJour");
    p.naissance.mois = lire_spin(w, "WGgspinMois");
    p.naissance.annee = lire_spin(w, "WGgspinAnnee");
    p.sexe = lire_toggle(w, "WGgradioFemme") ? 'F' : 'H';
    lire_combo(w, "WGgcomboNationalite", p.nationalite, sizeof p.nationalite);
    lire_texte(w, "WGgentryTel", p.tel, sizeof p.tel);
    lire_texte(w, "WGgentryEmail", p.email, sizeof p.email);
    lire_texte(w, "WGgentryAdresse", p.adresse, sizeof p.adresse);
    p.newsletter = lire_toggle(w, "WGgcheckNews");
    p.assistance = lire_toggle(w, "WGgcheckAssist");
    p.bloque = lire_toggle(w, "WGgcheckBloque");
    lire_texte(w, "WGgentryMotif", p.motif, sizeof p.motif);
    if (!p.bloque || p.motif[0] == '\0') strcpy(p.motif, "-");
    return p;
}

void passagers_selectionner(GtkWidget *w)
{
    char id[8];
    Passager p;
    if (!id_selectionne(w, id)) return;
    p = chercher_passager(FICHIER, id);
    if (p.id[0] == '\0') return;
    strcpy(id_courant, p.id);
    set_label(w, "WGglabelId", p.id);
    ecrire_texte(w, "WGgentryCin", p.cin);
    ecrire_texte(w, "WGgentryNom", p.nom);
    ecrire_texte(w, "WGgentryPrenom", p.prenom);
    ecrire_spin(w, "WGgspinJour", p.naissance.jour);
    ecrire_spin(w, "WGgspinMois", p.naissance.mois);
    ecrire_spin(w, "WGgspinAnnee", p.naissance.annee);
    ecrire_toggle(w, p.sexe == 'F' ? "WGgradioFemme" : "WGgradioHomme", 1);
    choisir_combo(w, "WGgcomboNationalite", p.nationalite);
    ecrire_texte(w, "WGgentryTel", p.tel);
    ecrire_texte(w, "WGgentryEmail", p.email);
    ecrire_texte(w, "WGgentryAdresse", p.adresse);
    ecrire_toggle(w, "WGgcheckNews", p.newsletter);
    ecrire_toggle(w, "WGgcheckAssist", p.assistance);
    ecrire_toggle(w, "WGgcheckBloque", p.bloque);
    ecrire_texte(w, "WGgentryMotif", p.bloque ? p.motif : "");
}

void passagers_ajouter(GtkWidget *w)
{
    Passager p = lire_formulaire(w);
    const char *erreur;
    generer_id(FICHIER, p.id);
    erreur = verifier_passager(FICHIER, p);
    if (erreur) { message_admin(w, erreur, 0); return; }
    if (!ajouter_passager(FICHIER, p)) { message_admin(w, "Echec de l'ajout.", 0); return; }
    passagers_vider(w);
    afficher(w);
    message_admin(w, "Passager ajoute avec succes.", 1);
}

void passagers_modifier(GtkWidget *w)
{
    Passager p, ancien;
    const char *erreur;
    if (id_courant[0] == '\0') {
        message_admin(w, "Double-cliquez d'abord sur un passager.", 0);
        return;
    }
    ancien = chercher_passager(FICHIER, id_courant);
    p = lire_formulaire(w);
    strcpy(p.id, id_courant);
    p.points = ancien.points;
    p.vols = ancien.vols;
    erreur = verifier_passager(FICHIER, p);
    if (erreur) { message_admin(w, erreur, 0); return; }
    if (!modifier_passager(FICHIER, id_courant, p)) {
        message_admin(w, "Echec de la modification.", 0);
        return;
    }
    passagers_vider(w);
    afficher(w);
    message_admin(w, "Passager modifie avec succes.", 1);
}

/* supprime les lignes cochees, sinon la ligne selectionnee */
void passagers_supprimer(GtkWidget *w)
{
    GtkTreeModel *m = gtk_tree_view_get_model(GTK_TREE_VIEW(lookup_widget(w, "WGgtreeview")));
    GtkTreeIter it;
    static char ids[MAX_PASSAGERS][8];
    int n = 0, i, ok = 0;
    char msg[96];
    gboolean suite = gtk_tree_model_get_iter_first(m, &it);
    while (suite) {
        gboolean v;
        gchar *s;
        gtk_tree_model_get(m, &it, C_COCHE, &v, C_ID, &s, -1);
        if (v) g_strlcpy(ids[n++], s, 8);
        g_free(s);
        suite = gtk_tree_model_iter_next(m, &it);
    }
    if (n == 0 && id_selectionne(w, ids[0])) n = 1;
    if (n == 0) { message_admin(w, "Cochez ou selectionnez un passager.", 0); return; }
    g_snprintf(msg, sizeof msg, "Supprimer %d passager(s) ?", n);
    if (!confirmer(msg)) return;
    for (i = 0; i < n; i++) ok += supprimer_passager(FICHIER, ids[i]);
    g_snprintf(msg, sizeof msg, "%d/%d passager(s) supprime(s).", ok, n);
    passagers_vider(w);
    afficher(w);
    message_admin(w, msg, ok == n);
}

void passagers_chercher(GtkWidget *w) { afficher(w); }

void passagers_reinitialiser(GtkWidget *w)
{
    ordre_tri = 0;
    ecrire_texte(w, "WGgentryRecherche", "");
    ecrire_spin(w, "WGgspinMontant", 0);
    passagers_vider(w);
    afficher(w);
}

void passagers_trier(GtkWidget *w, int ordre)
{
    ordre_tri = ordre;
    afficher(w);
}

void passagers_calculer(GtkWidget *w)
{
    GtkSpinButton *s = GTK_SPIN_BUTTON(lookup_widget(w, "WGgspinMontant"));
    char id[8], msg[200];
    double montant, paye;
    int taux;
    Passager p;

    gtk_spin_button_update(s);
    montant = gtk_spin_button_get_value(s);
    if (!id_selectionne(w, id) || montant <= 0) {
        message(GTK_MESSAGE_WARNING, "Selectionnez un passager et saisissez le prix.");
        return;
    }
    p = chercher_passager(FICHIER, id);
    if (p.id[0] == '\0') return;
    if (p.bloque) { message(GTK_MESSAGE_ERROR, "Compte bloque."); return; }

    taux = remise(p.points);
    paye = montant * (100 - taux) / 100;
    p.points += calculer_points(paye);
    p.vols++;
    if (!modifier_passager(FICHIER, id, p)) { message(GTK_MESSAGE_ERROR, "Echec du calcul."); return; }
    ajouter_historique(FHISTORIQUE, id, paye);
    g_snprintf(msg, sizeof msg, "Remise : %d%%\nA payer : %.2f DT\nPoints gagnes : %d\nTotal : %d (%s)",
               taux, paye, calculer_points(paye), p.points, niveau_fidelite(p.points));
    message(GTK_MESSAGE_INFO, msg);
    afficher(w);
}

void passagers_statistiques(GtkWidget *w)
{
    static Passager t[MAX_PASSAGERS];
    int n = charger_passagers(FICHIER, t, MAX_PASSAGERS), i, top = 0, niv[4] = {0}, age[4] = {0};
    char msg[400];
    for (i = 0; i < n; i++) {
        int a = calculer_age(t[i].naissance), pts = t[i].points;
        niv[pts >= SEUIL_PLATINUM ? 3 : pts >= SEUIL_GOLD ? 2 : pts >= SEUIL_SILVER ? 1 : 0]++;
        age[a < 18 ? 0 : a < 36 ? 1 : a < 60 ? 2 : 3]++;
        if (t[i].vols > t[top].vols) top = i;
    }
    g_snprintf(msg, sizeof msg, "Standard : %d   Silver : %d   Gold : %d   Platinum : %d\n\n"
        "Moins de 18 ans : %d\n18-35 ans : %d\n36-59 ans : %d\n60 ans et plus : %d\n\nPlus de vols : %s",
        niv[0], niv[1], niv[2], niv[3], age[0], age[1], age[2], age[3], n ? t[top].nom : "-");
    message(GTK_MESSAGE_INFO, msg);
}

/* ---------- Espace passager ---------- */
static void editable(GtkWidget *w, int v)
{
    char *modifiables[] = {"WGentryTel", "WGentryEmail", "WGentryAdresse"};
    char *fixes[] = {"WGentryCin", "WGentryNom", "WGentryPrenom", "WGentryDate"};
    int i;
    for (i = 0; i < 3; i++)
        gtk_editable_set_editable(GTK_EDITABLE(lookup_widget(w, modifiables[i])), v);
    for (i = 0; i < 4; i++)
        gtk_editable_set_editable(GTK_EDITABLE(lookup_widget(w, fixes[i])), FALSE);
    gtk_button_set_label(GTK_BUTTON(lookup_widget(w, "WGboutonModifier")),
                         v ? "Enregistrer" : "Modifier mes informations");
    edition = v;
}

static void afficher_vols(GtkWidget *w, const char *id)
{
    const char *titres[] = {"Date", "Paye (DT)", "Points"};
    GtkTreeView *tv = GTK_TREE_VIEW(lookup_widget(w, "WGtreeviewVols"));
    GtkListStore *s = gtk_list_store_new(3, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    GtkTreeIter it;
    Historique h[10];
    int i, n = charger_historique(FHISTORIQUE, id, h, 10);
    char montant[32];
    if (gtk_tree_view_get_column(tv, 0) == NULL)
        for (i = 0; i < 3; i++)
            gtk_tree_view_insert_column_with_attributes(tv, -1, titres[i],
                gtk_cell_renderer_text_new(), "text", i, NULL);
    for (i = 0; i < n; i++) {
        g_snprintf(montant, sizeof montant, "%.2f", h[i].montant);
        gtk_list_store_append(s, &it);
        gtk_list_store_set(s, &it, 0, h[i].date, 1, montant, 2, h[i].points, -1);
    }
    gtk_tree_view_set_model(tv, GTK_TREE_MODEL(s));
    g_object_unref(s);
}

void passagers_ouvrir_espace(GtkWidget *w)
{
    Passager p = chercher_passager(FICHIER, login_connecte());
    char buf[256];
    char *champs[] = {"WGentryCin", "WGentryNom", "WGentryPrenom", "WGentryDate",
                      "WGentryTel", "WGentryEmail", "WGentryAdresse"};
    int i;

    for (i = 0; i < 7; i++) ecrire_texte(w, champs[i], "");
    message_infos(w, "", 1);                 /* pas d'ancien message */
    editable(w, 0);
    gtk_widget_set_sensitive(lookup_widget(w, "WGboutonModifier"), p.id[0] && !p.bloque);
    set_label(w, "WGlabelNiveau", "");
    set_label(w, "WGlabelPoints", "");
    set_label(w, "WGlabelAvantages", "");
    afficher_vols(w, "");
    if (p.id[0] == '\0') { message(GTK_MESSAGE_WARNING, "Fiche passager introuvable."); return; }
    if (p.bloque) {
        g_snprintf(buf, sizeof buf, "Votre compte est bloque.\nMotif : %s", p.motif);
        message(GTK_MESSAGE_WARNING, buf);
        return;
    }
    ecrire_texte(w, "WGentryCin", p.cin);
    ecrire_texte(w, "WGentryNom", p.nom);
    ecrire_texte(w, "WGentryPrenom", p.prenom);
    g_snprintf(buf, sizeof buf, "%02d/%02d/%d", p.naissance.jour, p.naissance.mois, p.naissance.annee);
    ecrire_texte(w, "WGentryDate", buf);
    ecrire_texte(w, "WGentryTel", p.tel);
    ecrire_texte(w, "WGentryEmail", p.email);
    ecrire_texte(w, "WGentryAdresse", p.adresse);
    set_label(w, "WGlabelNiveau", niveau_fidelite(p.points));
    g_snprintf(buf, sizeof buf, "%d", p.points);
    set_label(w, "WGlabelPoints", buf);
    g_snprintf(buf, sizeof buf, "Votre remise : %d%%\nSilver (%d pts) : 5%%\nGold (%d pts) : 10%%\n"
        "Platinum (%d pts) : 15%%", remise(p.points), SEUIL_SILVER, SEUIL_GOLD, SEUIL_PLATINUM);
    set_label(w, "WGlabelAvantages", buf);
    afficher_vols(w, p.id);
}

void passagers_modifier_infos(GtkWidget *w)
{
    Passager p;
    const char *erreur;
    if (!edition) { editable(w, 1); return; }
    p = chercher_passager(FICHIER, login_connecte());
    if (p.id[0] == '\0') return;
    lire_texte(w, "WGentryTel", p.tel, sizeof p.tel);
    lire_texte(w, "WGentryEmail", p.email, sizeof p.email);
    lire_texte(w, "WGentryAdresse", p.adresse, sizeof p.adresse);
    erreur = verifier_passager(FICHIER, p);
    if (erreur) message_infos(w, erreur, 0);
    else if (!modifier_passager(FICHIER, p.id, p)) message_infos(w, "Echec de la modification.", 0);
    else { message_infos(w, "Coordonnees mises a jour.", 1); editable(w, 0); }
}
