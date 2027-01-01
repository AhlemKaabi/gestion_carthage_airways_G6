#include "aeroport_vol.h"
#include "aeroport_ui.h"
#include "aeroport.h"
#include "support.h"
#include <string.h>

#define FICHIER "../data/aeroports.txt"
#define RESULTATS "../data/aeroports_resultats.txt"

static void message(GtkWidget *w, const char *texte)
{
    GtkWidget *fenetre = gtk_widget_get_toplevel(w);

    GtkWidget *dialogue = gtk_message_dialog_new(
        GTK_IS_WINDOW(fenetre) ? GTK_WINDOW(fenetre) : NULL,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "%s", texte);

    gtk_dialog_run(GTK_DIALOG(dialogue));
    gtk_widget_destroy(dialogue);
}

static int copier_champ(GtkWidget *w, const char *nom,
                        char *destination, size_t taille)
{
    GtkWidget *champ = lookup_widget(w, nom);

    if (!GTK_IS_ENTRY(champ))
        return 0;

    const char *texte = gtk_entry_get_text(GTK_ENTRY(champ));

    if (strlen(texte) >= taille)
        return 0;

    strcpy(destination, texte);
    return 1;
}

static int lire_formulaire(GtkWidget *w, Aeroport *a)
{
    int i;
    gchar *statut;
    GtkWidget *pistes;
    GtkWidget *capacite;
    GtkWidget *combo;

    if (!copier_champ(w, "SB_code_iata",
                      a->code_iata, sizeof(a->code_iata)) ||
        !copier_champ(w, "SB_nom_aeroport",
                      a->nom, sizeof(a->nom)) ||
        !copier_champ(w, "SB_ville",
                      a->ville, sizeof(a->ville)) ||
        !copier_champ(w, "SB_pays",
                      a->pays, sizeof(a->pays)))
        return 0;

    for (i = 0; a->code_iata[i]; i++)
        a->code_iata[i] = g_ascii_toupper(a->code_iata[i]);

    pistes = lookup_widget(w, "SB_nombre_de_pistes");
    capacite = lookup_widget(w, "SB_capacite_aeroport");
    combo = lookup_widget(w, "SB_statut_aeroport");

    if (!GTK_IS_SPIN_BUTTON(pistes) ||
        !GTK_IS_SPIN_BUTTON(capacite) ||
        !GTK_IS_COMBO_BOX(combo))
        return 0;

    a->nb_pistes = gtk_spin_button_get_value_as_int(
        GTK_SPIN_BUTTON(pistes));

    a->capacite = gtk_spin_button_get_value_as_int(
        GTK_SPIN_BUTTON(capacite));

    statut = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo));

    if (statut == NULL)
        return 0;

    if (strlen(statut) >= sizeof(a->statut))
    {
        g_free(statut);
        return 0;
    }

    strcpy(a->statut, statut);
    g_free(statut);

    return aeroport_valide(*a);
}

static void initialiser_colonnes(GtkTreeView *vue)
{
    const char *titres[] = {
        "IATA", "Nom", "Ville", "Pays",
        "Pistes", "Statut", "Capacite"
    };

    int i;

    if (gtk_tree_view_get_column(vue, 0) != NULL)
        return;

    for (i = 0; i < 7; i++)
    {
        GtkCellRenderer *r = gtk_cell_renderer_text_new();

        GtkTreeViewColumn *colonne =
            gtk_tree_view_column_new_with_attributes(
                titres[i], r, "text", i, NULL);

        gtk_tree_view_column_set_resizable(colonne, TRUE);

        gtk_tree_view_append_column(vue, colonne);
    }
}

static int correspond(GtkWidget *w, Aeroport a, const char *critere)
{
    gchar *iata = g_utf8_casefold(a.code_iata, -1);
    gchar *ville = g_utf8_casefold(a.ville, -1);
    gchar *recherche = g_utf8_casefold(critere, -1);

    int ok = strstr(iata, recherche) != NULL ||
             strstr(ville, recherche) != NULL;

    (void)w;

    g_free(iata);
    g_free(ville);
    g_free(recherche);

    return ok;
}

static void afficher_fichier(GtkWidget *w,
                             const char *nom_vue,
                             const char *fichier,
                             const char *filtre)
{
    GtkWidget *objet = lookup_widget(w, nom_vue);

    if (!GTK_IS_TREE_VIEW(objet))
    {
        message(w, "Tableau introuvable dans Glade.");
        return;
    }

    GtkTreeView *vue = GTK_TREE_VIEW(objet);

    initialiser_colonnes(vue);

    GtkListStore *liste = gtk_list_store_new(7,
        G_TYPE_STRING, G_TYPE_STRING,
        G_TYPE_STRING, G_TYPE_STRING,
        G_TYPE_INT, G_TYPE_STRING, G_TYPE_INT);

    FILE *f = fopen(fichier, "r");
    Aeroport a;
    GtkTreeIter iter;
    int r = 0;

    if (f == NULL)
    {
        g_object_unref(liste);
        message(w, "Impossible d'ouvrir le fichier.");
        return;
    }

    while ((r = lire_aeroport(f, &a)) == 1)
    {
        if (filtre != NULL && !correspond(w, a, filtre))
            continue;

        gtk_list_store_append(liste, &iter);

        gtk_list_store_set(liste, &iter,
            0, a.code_iata,
            1, a.nom,
            2, a.ville,
            3, a.pays,
            4, a.nb_pistes,
            5, a.statut,
            6, a.capacite,
            -1);
    }

    fclose(f);

    if (r < 0)
    {
        g_object_unref(liste);
        message(w, "Erreur dans les donnees du fichier.");
        return;
    }

    gtk_tree_view_set_model(vue, GTK_TREE_MODEL(liste));
    g_object_unref(liste);
}

static int code_selectionne(GtkWidget *w, char code[4])
{
    GtkWidget *objet =
        lookup_widget(w, "SB_treeview_aeroports");

    GtkTreeModel *model;
    GtkTreeIter iter;
    gchar *valeur = NULL;

    if (!GTK_IS_TREE_VIEW(objet))
        return 0;

    GtkTreeSelection *selection =
        gtk_tree_view_get_selection(GTK_TREE_VIEW(objet));

    if (!gtk_tree_selection_get_selected(
                         selection, &model, &iter))
        return 0;

    gtk_tree_model_get(model, &iter, 0, &valeur, -1);

    if (valeur == NULL)
        return 0;

    g_strlcpy(code, valeur, 4);
    g_free(valeur);

    return 1;
}

void sb_afficher(GtkWidget *w)
{
    GtkWidget *champ =
        lookup_widget(w, "SB_entry_recherche");

    if (GTK_IS_ENTRY(champ))
        gtk_entry_set_text(GTK_ENTRY(champ), "");

    afficher_fichier(w, "SB_treeview_aeroports",
                      FICHIER, NULL);
}

void sb_ajouter(GtkWidget *w)
{
    Aeroport a;
    int r;

    if (!lire_formulaire(w, &a))
    {
        message(w, "Verifiez les champs et le statut.");
        return;
    }

    r = ajouter_aeroport(FICHIER, a);

    if (r == 1)
    {
        sb_afficher(w);
        message(w, "Aeroport ajoute avec succes.");
    }
    else if (r == -3)
        message(w, "Ce code IATA existe deja.");
    else
        message(w, "Erreur lors de l'ajout.");
}

void sb_modifier(GtkWidget *w)
{
    Aeroport a;
    char code[4];

    if (!code_selectionne(w, code))
    {
        message(w, "Selectionnez un aeroport dans le tableau.");
        return;
    }

    if (!lire_formulaire(w, &a))
    {
        message(w, "Verifiez les champs saisis.");
        return;
    }

    if (strcmp(code, a.code_iata) != 0)
    {
        message(w, "Le code IATA ne peut pas etre modifie.");
        return;
    }

    if (modifier_aeroport(FICHIER, code, a) == 1)
    {
        sb_afficher(w);
        message(w, "Aeroport modifie.");
    }
    else
        message(w, "Erreur lors de la modification.");
}

void sb_supprimer(GtkWidget *w)
{
    char code[4];

    if (!code_selectionne(w, code))
    {
        message(w, "Selectionnez un aeroport a supprimer.");
        return;
    }

    GtkWidget *fenetre = gtk_widget_get_toplevel(w);

    GtkWidget *dialogue = gtk_message_dialog_new(
        GTK_WINDOW(fenetre),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_NONE,
        "Supprimer l'aeroport %s ?", code);

    gtk_dialog_add_buttons(GTK_DIALOG(dialogue),
        "Non", GTK_RESPONSE_NO,
        "Oui", GTK_RESPONSE_YES, NULL);

    int choix = gtk_dialog_run(GTK_DIALOG(dialogue));
    gtk_widget_destroy(dialogue);

    if (choix != GTK_RESPONSE_YES)
        return;

    int utilise = aeroport_utilise(code);

    if (utilise == 1)
    {
        message(w, "Suppression impossible : aeroport affecte a un vol.");
        return;
    }

    if (utilise < 0)
    {
        message(w, "Erreur de verification des affectations.");
        return;
    }

    if (supprimer_aeroport(FICHIER, code) == 1)
    {
        sb_afficher(w);
        message(w, "Aeroport supprime.");
    }
    else
        message(w, "Erreur lors de la suppression.");
}

void sb_rechercher(GtkWidget *w)
{
    GtkWidget *champ =
        lookup_widget(w, "SB_entry_recherche");

    if (!GTK_IS_ENTRY(champ))
        return;

    const char *critere =
        gtk_entry_get_text(GTK_ENTRY(champ));

    GtkWidget *check =
        lookup_widget(w, "SB_check_ouverts");

    GtkWidget *radio_iata =
        lookup_widget(w, "SB_radio_iata");

    GtkWidget *radio_ville =
        lookup_widget(w, "SB_radio_ville");

    if (!GTK_IS_TOGGLE_BUTTON(check) ||
        !GTK_IS_RADIO_BUTTON(radio_iata) ||
        !GTK_IS_RADIO_BUTTON(radio_ville))
    {
        message(w, "Filtres introuvables.");
        return;
    }

    int ouverts_uniquement =
        gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check));

    ModeRechercheAeroport mode = RECHERCHE_TOUS;

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_iata)))
        mode = RECHERCHE_IATA;
    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_ville)))
        mode = RECHERCHE_VILLE;

    int r = rechercher_aeroports_filtres(
        FICHIER, critere, RESULTATS, mode, ouverts_uniquement);

    if (r < 0)
    {
        message(w, "Erreur pendant la recherche.");
        return;
    }

    afficher_fichier(w, "SB_treeview_aeroports",
                      RESULTATS, NULL);

    if (r == 0)
        message(w, "Aucun aeroport trouve.");
}

void sb_rechercher_pass(GtkWidget *w)
{
    GtkWidget *champ =
        lookup_widget(w, "AERentryRecherchePass");

    if (!GTK_IS_ENTRY(champ))
        return;

    const char *critere =
        gtk_entry_get_text(GTK_ENTRY(champ));

    afficher_fichier(w, "AERtreeviewPass",
                      FICHIER, critere);
}

void sb_selection(GtkWidget *w)
{
    char code[4];
    Aeroport a;

    if (!code_selectionne(w, code))
        return;

    if (rechercher_aeroport(FICHIER, code, &a) != 1)
        return;

    gtk_entry_set_text(GTK_ENTRY(lookup_widget(
        w, "SB_code_iata")), a.code_iata);

    gtk_entry_set_text(GTK_ENTRY(lookup_widget(
        w, "SB_nom_aeroport")), a.nom);

    gtk_entry_set_text(GTK_ENTRY(lookup_widget(
        w, "SB_ville")), a.ville);

    gtk_entry_set_text(GTK_ENTRY(lookup_widget(
        w, "SB_pays")), a.pays);

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(w, "SB_nombre_de_pistes")),
        a.nb_pistes);

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(w, "SB_capacite_aeroport")),
        a.capacite);

    gtk_combo_box_set_active(GTK_COMBO_BOX(
        lookup_widget(w, "SB_statut_aeroport")),
        strcmp(a.statut, "Ouvert") == 0 ? 0 : 1);
}
