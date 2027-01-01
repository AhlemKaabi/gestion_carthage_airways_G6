#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>
#include "interface.h"
#include "support.h"
#include "aeroport.h"
#include "aeroport_vol.h"
#include "aeroport_vol_ui.h"
#include "outils.h"

static void message_vol(GtkWidget *w, const char *texte)
{
    GtkWidget *dialog;

    dialog = gtk_message_dialog_new(
        GTK_WINDOW(gtk_widget_get_toplevel(w)),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "%s", texte);

    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

static GtkListStore *initialiser_combo(GtkWidget *combo)
{
    GtkListStore *store;
    GtkCellRenderer *renderer;

    store = gtk_list_store_new(2,
                               G_TYPE_STRING,
                               G_TYPE_STRING);

    gtk_combo_box_set_model(GTK_COMBO_BOX(combo),
                            GTK_TREE_MODEL(store));

    gtk_cell_layout_clear(GTK_CELL_LAYOUT(combo));

    renderer = gtk_cell_renderer_text_new();

    gtk_cell_layout_pack_start(GTK_CELL_LAYOUT(combo),
                               renderer, TRUE);

    gtk_cell_layout_set_attributes(GTK_CELL_LAYOUT(combo),
                                   renderer, "text", 0, NULL);

    return store;
}

static void ajouter_combo(GtkListStore *store,
                          const char *texte,
                          const char *code)
{
    GtkTreeIter iter;

    gtk_list_store_append(store, &iter);

    gtk_list_store_set(store, &iter,
                       0, texte,
                       1, code, -1);
}

static gchar *selection_combo(GtkWidget *combo)
{
    GtkTreeIter iter;
    gchar *code = NULL;

    if (gtk_combo_box_get_active_iter(GTK_COMBO_BOX(combo), &iter))
    {
        gtk_tree_model_get(
            gtk_combo_box_get_model(GTK_COMBO_BOX(combo)),
            &iter, 1, &code, -1);
    }

    return code;
}

void sb_ouvrir_affectation(GtkWidget *w)
{
    GtkWidget *vol, *depart, *arrivee;
    GtkListStore *sv, *sd, *sa;
    FILE *f;
    Aeroport a;
    char ligne[128], id[20], date[11], texte[150];

    vol = lookup_widget(w, "SB_combo_vol");
    depart = lookup_widget(w, "SB_combo_depart");
    arrivee = lookup_widget(w, "SB_combo_arrivee");

    if (!vol || !depart || !arrivee)
    {
        message_vol(w, "ComboBox introuvable.");
        return;
    }

    sv = initialiser_combo(vol);
    sd = initialiser_combo(depart);
    sa = initialiser_combo(arrivee);

    f = fopen("../data/vols_aeroports_demo.txt", "r");

    if (f != NULL)
    {
        while (fgets(ligne, sizeof(ligne), f))
        {
            if (sscanf(ligne, "%19[^|]|%10[^\r\n]", id, date) == 2)
            {
                snprintf(texte, sizeof(texte),
                         "%s - %s", id, date);

                ajouter_combo(sv, texte, id);
            }
        }

        fclose(f);
    }

    f = fopen("../data/aeroports.txt", "r");

    if (f != NULL)
    {
        while (lire_aeroport(f, &a) == 1)
        {
            if (strcmp(a.statut, "Ouvert") == 0)
            {
                snprintf(texte, sizeof(texte),
                         "%s - %s", a.code_iata, a.nom);

                ajouter_combo(sd, texte, a.code_iata);
                ajouter_combo(sa, texte, a.code_iata);
            }
        }

        fclose(f);
    }

    g_object_unref(sv);
    g_object_unref(sd);
    g_object_unref(sa);

    changer_onglet(w, "SBnotebookAeroports", 1);
}

void sb_confirmer_affectation(GtkWidget *w)
{
    gchar *id, *dep, *arr;
    int r;

    id = selection_combo(lookup_widget(w, "SB_combo_vol"));
    dep = selection_combo(lookup_widget(w, "SB_combo_depart"));
    arr = selection_combo(lookup_widget(w, "SB_combo_arrivee"));

    if (id == NULL || dep == NULL || arr == NULL)
    {
        message_vol(w, "Veuillez remplir les trois selections.");
    }
    else
    {
        r = affecter_aeroports(id, dep, arr);

        switch (r)
        {
            case 1:
                message_vol(w, "Affectation effectuee avec succes.");
                break;
            case -2:
                message_vol(w, "Vol inexistant.");
                break;
            case -3:
                message_vol(w, "Aeroport inexistant.");
                break;
            case -4:
                message_vol(w, "Le depart et l'arrivee doivent etre differents.");
                break;
            case -5:
                message_vol(w, "Un des aeroports est ferme.");
                break;
            default:
                message_vol(w, "Erreur lors de l'affectation.");
        }
    }

    g_free(id);
    g_free(dep);
    g_free(arr);
}

void sb_fermer_fenetre(GtkWidget *w)
{
    changer_onglet(w, "SBnotebookAeroports", 0);
}

/* Verifier le format et la validite d'une date */
static int date_valide(const char *date)
{
    int annee, mois, jour;
    int i;

    if (strlen(date) != 10)
        return 0;

    for (i = 0; i < 10; i++)
    {
        if (i == 4 || i == 7)
        {
            if (date[i] != '-')
                return 0;
        }
        else if (!g_ascii_isdigit(date[i]))
            return 0;
    }

    if (sscanf(date, "%d-%d-%d",
               &annee, &mois, &jour) != 3)
        return 0;

    if (annee < 1 || mois < 1 || mois > 12 ||
        jour < 1 || jour > 31)
        return 0;

    return g_date_valid_dmy(jour, mois, annee);
}

/* Ouvrir la fenetre des statistiques */
void sb_ouvrir_statistiques(GtkWidget *w)
{
    GtkWidget *tree;
    GList *colonnes, *p;
    const char *titres[] = {
        "IATA", "Aeroport", "Departs", "Arrivees"
    };
    int i;

    tree = lookup_widget(w, "SB_treeview_statistiques");

    if (!GTK_IS_TREE_VIEW(tree))
    {
        message_vol(w, "Tableau statistique introuvable.");
        return;
    }

    colonnes = gtk_tree_view_get_columns(GTK_TREE_VIEW(tree));

    for (p = colonnes; p != NULL; p = p->next)
        gtk_tree_view_remove_column(GTK_TREE_VIEW(tree), p->data);

    g_list_free(colonnes);

    for (i = 0; i < 4; i++)
    {
        gtk_tree_view_insert_column_with_attributes(
            GTK_TREE_VIEW(tree), -1,
            titres[i],
            gtk_cell_renderer_text_new(),
            "text", i, NULL);
    }

    gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(tree), TRUE);

    changer_onglet(w, "SBnotebookAeroports", 2);
    sb_calculer_statistiques(w);
}

/* Lit jour, mois et annee dans 3 spin buttons (quand = "debut" ou "fin")
   et ecrit la date au format "AAAA-MM-JJ" */
static void lire_date_spins(GtkWidget *w, const char *quand, char date[11])
{
    char nom[30];
    int jour, mois, annee;

    sprintf(nom, "SB_spin_jour_%s", quand);
    jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(lookup_widget(w, nom)));
    sprintf(nom, "SB_spin_mois_%s", quand);
    mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(lookup_widget(w, nom)));
    sprintf(nom, "SB_spin_annee_%s", quand);
    annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(lookup_widget(w, nom)));

    snprintf(date, 11, "%04d-%02d-%02d", annee, mois, jour);
}

/* Calculer et afficher les statistiques */
void sb_calculer_statistiques(GtkWidget *w)
{
    GtkWidget *tree, *label;
    GtkListStore *store;
    GtkTreeIter iter;
    char debut[11], fin[11];
    Aeroport a;
    FILE *f;
    int dep, arr, total = 0;
    int r, ok = 1;
    char texte[100];

    tree = lookup_widget(w, "SB_treeview_statistiques");
    label = lookup_widget(w, "SB_label_total_vols");

    if (!GTK_IS_TREE_VIEW(tree) || !GTK_IS_LABEL(label))
    {
        message_vol(w, "Widget statistique introuvable.");
        return;
    }

    lire_date_spins(w, "debut", debut);
    lire_date_spins(w, "fin", fin);

    if (!date_valide(debut) || !date_valide(fin))
    {
        message_vol(w, "Date invalide (ce jour n'existe pas dans ce mois).");
        return;
    }

    if (strcmp(debut, fin) > 0)
    {
        message_vol(w, "La date de debut doit preceder la date de fin.");
        return;
    }

    f = fopen("../data/aeroports.txt", "r");

    if (f == NULL)
    {
        message_vol(w, "Impossible de lire les aeroports.");
        return;
    }

    store = gtk_list_store_new(4,
                               G_TYPE_STRING,
                               G_TYPE_STRING,
                               G_TYPE_INT,
                               G_TYPE_INT);

    while ((r = lire_aeroport(f, &a)) == 1)
    {
        if (statistiques_aeroport(a.code_iata,
                                 debut, fin,
                                 &dep, &arr) != 1)
        {
            ok = 0;
            break;
        }

        gtk_list_store_append(store, &iter);

        gtk_list_store_set(store, &iter,
                           0, a.code_iata,
                           1, a.nom,
                           2, dep,
                           3, arr, -1);

        total += dep;
    }

    fclose(f);

    if (r < 0 || !ok)
    {
        g_object_unref(store);
        message_vol(w, "Erreur de lecture des statistiques.");
        return;
    }

    gtk_tree_view_set_model(GTK_TREE_VIEW(tree),
                            GTK_TREE_MODEL(store));

    g_object_unref(store);

    snprintf(texte, sizeof(texte),
             "Total des vols affectes : %d", total);

    gtk_label_set_text(GTK_LABEL(label), texte);
}
