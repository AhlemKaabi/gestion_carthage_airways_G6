#include <time.h>
#include "reservation.h"

// 1. Ajouter une réservation
int ajouter_reservation(char *filename, Reservation r)
{
    Reservation temp = chercher_reservation(filename, r.id_res);
    if (strcmp(temp.id_res, "-1") != 0)
    {
        return 0; // L'ID existe déjà 
    }

    FILE *f = fopen(filename, "a");
    if (f != NULL)
    {
        fprintf(f, "%s %s %s %d %d %d %s %s %d %d %d %.2lf %s\n",
                r.id_res, r.id_passager, r.num_vol,
                r.date_res.jour, r.date_res.mois, r.date_res.annee,
                r.classe, r.siege, r.repas, r.pmr, r.bagages,
                r.prix_total, r.statut);
        fclose(f);
        return 1;
    }
    return 0;
}

// 2. Modifier une réservation existante
int modifier_reservation(char *filename, char *id_res, Reservation nouv)
{
    int tr = 0;
    Reservation r;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("nouv.txt", "w");

    if (f != NULL && f2 != NULL)
    {
        while (fscanf(f, "%s %s %s %d %d %d %s %s %d %d %d %lf %s\n",
                      r.id_res, r.id_passager, r.num_vol,
                      &r.date_res.jour, &r.date_res.mois, &r.date_res.annee,
                      r.classe, r.siege, &r.repas, &r.pmr, &r.bagages,
                      &r.prix_total, r.statut) != EOF)
        {
            if (strcmp(r.id_res, id_res) == 0)
            {
                fprintf(f2, "%s %s %s %d %d %d %s %s %d %d %d %.2lf %s\n",
                        nouv.id_res, nouv.id_passager, nouv.num_vol,
                        nouv.date_res.jour, nouv.date_res.mois, nouv.date_res.annee,
                        nouv.classe, nouv.siege, nouv.repas, nouv.pmr, nouv.bagages,
                        nouv.prix_total, nouv.statut);
                tr = 1;
            }
            else
            {
                fprintf(f2, "%s %s %s %d %d %d %s %s %d %d %d %.2lf %s\n",
                        r.id_res, r.id_passager, r.num_vol,
                        r.date_res.jour, r.date_res.mois, r.date_res.annee,
                        r.classe, r.siege, r.repas, r.pmr, r.bagages,
                        r.prix_total, r.statut);
            }
        }
    }
    if (f != NULL) fclose(f);
    if (f2 != NULL) fclose(f2);
    remove(filename);
    rename("nouv.txt", filename);
    return tr;
}

// 3. Supprimer une réservation
int supprimer_reservation(char *filename, char *id_res)
{
    int tr = 0;
    Reservation r;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("nouv.txt", "w");

    if (f != NULL && f2 != NULL)
    {
        while (fscanf(f, "%s %s %s %d %d %d %s %s %d %d %d %lf %s\n",
                      r.id_res, r.id_passager, r.num_vol,
                      &r.date_res.jour, &r.date_res.mois, &r.date_res.annee,
                      r.classe, r.siege, &r.repas, &r.pmr, &r.bagages,
                      &r.prix_total, r.statut) != EOF)
        {
            if (strcmp(r.id_res, id_res) == 0)
            {
                tr = 1;
            }
            else
            {
                fprintf(f2, "%s %s %s %d %d %d %s %s %d %d %d %.2lf %s\n",
                        r.id_res, r.id_passager, r.num_vol,
                        r.date_res.jour, r.date_res.mois, r.date_res.annee,
                        r.classe, r.siege, r.repas, r.pmr, r.bagages,
                        r.prix_total, r.statut);
            }
        }
    }
    if (f != NULL) fclose(f);
    if (f2 != NULL) fclose(f2);
    remove(filename);
    rename("nouv.txt", filename);
    return tr;
}

// 4. Chercher une réservation par ID
Reservation chercher_reservation(char *filename, char *id_res)
{
    Reservation r;
    int tr = 0;
    FILE *f = fopen(filename, "r");

    if (f != NULL)
    {
        while (tr == 0 && fscanf(f, "%s %s %s %d %d %d %s %s %d %d %d %lf %s\n",
                                 r.id_res, r.id_passager, r.num_vol,
                                 &r.date_res.jour, &r.date_res.mois, &r.date_res.annee,
                                 r.classe, r.siege, &r.repas, &r.pmr, &r.bagages,
                                 &r.prix_total, r.statut) != EOF)
        {
            if (strcmp(r.id_res, id_res) == 0)
            {
                tr = 1;
            }
        }
        fclose(f);
    }

    if (tr == 0)
    {
        strcpy(r.id_res, "-1");
    }
    return r;
}

// 5. Fonction spécifique : Calcul automatique du prix total
double calculer_prix_reservation(double prix_base, char *classe, int repas, int bagages, double remise_fidelite)
{
    double total = prix_base;

    // Coefficient selon la classe choisie
    if (strcmp(classe, "Affaires") == 0)
        total = total * 1.5;
    else if (strcmp(classe, "Premiere") == 0)
        total = total * 2.0;

    // Services supplémentaires 
    if (repas == 1)
        total += 15.0; // Repas particulier (+ 15 DT)

    // Assistance PMR est gratuite (+ 0 DT)
    total += (bagages * 30.0); // Bagages supp. (+ 30 DT par bagage)

    // Application de la remise fidélité (en pourcentage)
    if (remise_fidelite > 0)
        total = total * (1.0 - (remise_fidelite / 100.0));

    return total;
}

// 6. Option 1 : Détection de conflits d'horaires 
int verifier_conflit_horaire(char *file_res, char *file_vols, char *id_passager, VolInfo nouveau_vol)
{
    Reservation r;
    VolInfo v;
    int conflit = 0;

    FILE *fr = fopen(file_res, "r");
    if (fr == NULL) return 0;

    while (conflit == 0 && fscanf(fr, "%s %s %s %d %d %d %s %s %d %d %d %lf %s\n",
                                  r.id_res, r.id_passager, r.num_vol,
                                  &r.date_res.jour, &r.date_res.mois, &r.date_res.annee,
                                  r.classe, r.siege, &r.repas, &r.pmr, &r.bagages,
                                  &r.prix_total, r.statut) != EOF)
    {
        // Vérifier uniquement les réservations actives de ce passager
        if (strcmp(r.id_passager, id_passager) == 0 && strcmp(r.statut, "Annulee") != 0)
        {
            FILE *fv = fopen(file_vols , "r");
            if (fv != NULL)
            {
                while (fscanf(fv, "%s %s %s %d %d %d %d %d %lf\n",
                              v.num_vol, v.depart, v.destination,
                              &v.date_vol.jour, &v.date_vol.mois, &v.date_vol.annee,
                              &v.heure_dep, &v.heure_arr, &v.prix_base) != EOF)
                {
                    if (strcmp(r.num_vol, v.num_vol) == 0)
                    {
                        // tester s'ils sont de meme date 
                        if (v.date_vol.jour == nouveau_vol.date_vol.jour &&
                            v.date_vol.mois == nouveau_vol.date_vol.mois &&
                            v.date_vol.annee == nouveau_vol.date_vol.annee)
                        {
                            // Chevauchement des créneaux horaires
                            if (nouveau_vol.heure_dep < v.heure_arr && nouveau_vol.heure_arr > v.heure_dep)
                            {
                                conflit = 1;
                            }
                        }
                    }
                }
                fclose(fv);
            }
        }
    }
    fclose(fr);
    return conflit;
}

// 7. Espace Passager : Modifier uniquement le siège
int modifier_siege_passager(char *filename, char *id_res, char *nouveau_siege)
{
    Reservation r = chercher_reservation(filename, id_res);
    if (strcmp(r.id_res, "-1") == 0)
        return 0;

    strcpy(r.siege, nouveau_siege);
    return modifier_reservation(filename, id_res, r);
}

// 8. Option 2 : Politique d'annulation et calcul du remboursement
double annuler_reservation_passager(char *filename, char *id_res, double heures_avant_depart)
{
    Reservation r = chercher_reservation(filename, id_res);
    if (strcmp(r.id_res, "-1") == 0)
        return -1.0;

    strcpy(r.statut, "Annulee");
    modifier_reservation(filename, id_res, r);

    if (heures_avant_depart > 48)
        return r.prix_total;          // 100% de remboursement
    else if (heures_avant_depart >= 24)
        return r.prix_total * 0.50;   // 50% de remboursement
    else
        return 0.0;                   // 0% de remboursement
}

/* ================== Ajouts pour l'interface graphique ================== */

/* Cherche un vol par son numero */
int chercher_vol_res(char *file_vols, char *num_vol, VolInfo *v)
{
    int tr = 0;
    FILE *f = fopen(file_vols, "r");

    if (f != NULL)
    {
        while (tr == 0 && fscanf(f, "%19s %29s %29s %d %d %d %d %d %lf",
                                 v->num_vol, v->depart, v->destination,
                                 &v->date_vol.jour, &v->date_vol.mois, &v->date_vol.annee,
                                 &v->heure_dep, &v->heure_arr, &v->prix_base) == 9)
        {
            if (strcmp(v->num_vol, num_vol) == 0)
                tr = 1;
        }
        fclose(f);
    }
    return tr;
}

/* heure_dep est ecrite HHMM : 830 = 08h30 */
double heures_avant_vol(VolInfo v)
{
    struct tm t = {0};

    t.tm_mday = v.date_vol.jour;
    t.tm_mon = v.date_vol.mois - 1;        /* tm_mon va de 0 a 11 */
    t.tm_year = v.date_vol.annee - 1900;   /* tm_year compte depuis 1900 */
    t.tm_hour = v.heure_dep / 100;
    t.tm_min = v.heure_dep % 100;
    t.tm_isdst = -1;                       /* heure d'ete : le systeme decide */

    /* mktime : date -> secondes ; difftime : la difference en secondes */
    return difftime(mktime(&t), time(NULL)) / 3600;
}

DateRes aujourdhui_res(void)
{
    DateRes d;
    time_t t = time(NULL);
    struct tm *now = localtime(&t);

    d.jour = now->tm_mday;
    d.mois = now->tm_mon + 1;
    d.annee = now->tm_year + 1900;
    return d;
}

void nouvel_id_res(char *filename, char *id_res)
{
    Reservation r;
    int i = 0;

    do
    {
        i++;
        sprintf(id_res, "R%03d", i);
        r = chercher_reservation(filename, id_res);
    } while (strcmp(r.id_res, "-1") != 0);   /* -1 : cet ID est libre */
}

/* ================== Controles de saisie ================== */

/* Siege : 1 ou 2 chiffres puis une lettre de A a F (ex : 12A) */
static int siege_valide(char *siege)
{
    int n = strlen(siege), i;

    if (n < 2 || n > 3 || siege[0] == '0')
        return 0;
    for (i = 0; i < n - 1; i++)
        if (siege[i] < '0' || siege[i] > '9')
            return 0;
    return siege[n - 1] >= 'A' && siege[n - 1] <= 'F';
}

/* 1 si une AUTRE reservation non annulee a deja ce siege sur ce vol */
static int siege_occupe(char *filename, Reservation nouv)
{
    Reservation r;
    int occupe = 0;
    FILE *f = fopen(filename, "r");

    if (f == NULL)
        return 0;
    while (fscanf(f, "%19s %19s %19s %d %d %d %19s %9s %d %d %d %lf %19s",
                  r.id_res, r.id_passager, r.num_vol,
                  &r.date_res.jour, &r.date_res.mois, &r.date_res.annee,
                  r.classe, r.siege, &r.repas, &r.pmr, &r.bagages,
                  &r.prix_total, r.statut) == 13)
    {
        if (strcmp(r.num_vol, nouv.num_vol) == 0 && strcmp(r.siege, nouv.siege) == 0
            && strcmp(r.id_res, nouv.id_res) != 0 && strcmp(r.statut, "Annulee") != 0)
            occupe = 1;
    }
    fclose(f);
    return occupe;
}

static int date_valide(DateRes d)
{
    int jours[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (d.annee % 4 == 0 && (d.annee % 100 != 0 || d.annee % 400 == 0))
        jours[1] = 29;                     /* annee bissextile */
    if (d.mois < 1 || d.mois > 12)
        return 0;
    return d.jour >= 1 && d.jour <= jours[d.mois - 1];
}

int verifier_reservation(char *filename, Reservation r, char *message)
{
    /* un espace ou un champ vide decalerait toute la ligne du fichier */
    if (strlen(r.id_res) == 0 || strchr(r.id_res, ' ') != NULL)
    {
        strcpy(message, "ID reservation obligatoire, sans espace (ex : R001).");
        return 0;
    }
    if (strlen(r.id_passager) == 0 || strchr(r.id_passager, ' ') != NULL)
    {
        strcpy(message, "ID passager obligatoire, sans espace.");
        return 0;
    }
    if (date_valide(r.date_res) == 0)
    {
        strcpy(message, "Date de reservation invalide.");
        return 0;
    }
    if (siege_valide(r.siege) == 0)
    {
        strcpy(message, "Siege invalide (ex : 12A, lettre de A a F).");
        return 0;
    }
    if (strcmp(r.statut, "Annulee") != 0 && siege_occupe(filename, r) == 1)
    {
        strcpy(message, "Ce siege est deja pris sur ce vol.");
        return 0;
    }
    return 1;
}

/* ================== Affichage (treeview) ================== */

enum
{
    ID_RES,
    ID_PASSAGER,
    NUM_VOL,
    DATE_RES,
    CLASSE,
    SIEGE,
    SERVICES,
    PRIX,
    STATUT,
    COLUMNS_RES
};

void afficher_reservations(GtkWidget *liste, char *filename, char *id_passager,
                           char *num_vol, char *classe, char *statut)
{
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter iter;
    GtkListStore *store;
    FILE *f;
    Reservation r;
    char *titres[] = {"ID", "Passager", "Vol", "Date", "Classe",
                      "Siege", "Services", "Prix (DT)", "Statut"};
    char date[40], services[40], prix[40];
    int i;

    /* 1. les colonnes : seulement la premiere fois */
    if (gtk_tree_view_get_model(GTK_TREE_VIEW(liste)) == NULL)
    {
        for (i = 0; i < COLUMNS_RES; i++)
        {
            renderer = gtk_cell_renderer_text_new();
            column = gtk_tree_view_column_new_with_attributes(titres[i], renderer, "text", i, NULL);
            gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
        }
    }

    /* 2. le modele : 9 colonnes de texte */
    store = gtk_list_store_new(COLUMNS_RES, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);

    /* 3. une ligne du fichier = une ligne du modele */
    f = fopen(filename, "r");
    if (f != NULL)
    {
        while (fscanf(f, "%19s %19s %19s %d %d %d %19s %9s %d %d %d %lf %19s",
                      r.id_res, r.id_passager, r.num_vol,
                      &r.date_res.jour, &r.date_res.mois, &r.date_res.annee,
                      r.classe, r.siege, &r.repas, &r.pmr, &r.bagages,
                      &r.prix_total, r.statut) == 13)
        {
            /* critere vide = ignore, sinon il doit etre egal */
            if ((strlen(id_passager) == 0 || strcmp(id_passager, r.id_passager) == 0)
                && (strlen(num_vol) == 0 || strcmp(num_vol, r.num_vol) == 0)
                && (strlen(classe) == 0 || strcmp(classe, r.classe) == 0)
                && (strlen(statut) == 0 || strcmp(statut, r.statut) == 0))
            {
                sprintf(date, "%02d/%02d/%04d", r.date_res.jour, r.date_res.mois, r.date_res.annee);
                sprintf(prix, "%.3lf", r.prix_total);
                strcpy(services, "");
                if (r.repas == 1) strcat(services, "Repas ");
                if (r.pmr == 1) strcat(services, "PMR ");
                if (r.bagages > 0) strcat(services, "Bagage");

                gtk_list_store_append(store, &iter);
                gtk_list_store_set(store, &iter, ID_RES, r.id_res, ID_PASSAGER, r.id_passager,
                                   NUM_VOL, r.num_vol, DATE_RES, date, CLASSE, r.classe,
                                   SIEGE, r.siege, SERVICES, services, PRIX, prix,
                                   STATUT, r.statut, -1);
            }
        }
        fclose(f);
    }

    /* 4. donner le modele a la treeview */
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

enum
{
    VOL_NUM,
    VOL_DEPART,
    VOL_DESTINATION,
    VOL_DATE,
    VOL_HEURE_DEP,
    VOL_HEURE_ARR,
    VOL_PRIX,
    COLUMNS_VOL
};

/* Seulement les vols qui ne sont pas encore partis */
void afficher_vols_res(GtkWidget *liste, char *file_vols, char *depart, char *destination)
{
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter iter;
    GtkListStore *store;
    FILE *f;
    VolInfo v;
    char *titres[] = {"Vol", "Depart", "Destination", "Date", "Dep.", "Arr.", "Prix (DT)"};
    char date[40], heure_dep[30], heure_arr[30], prix[40];
    int i;

    /* 1. les colonnes : seulement la premiere fois */
    if (gtk_tree_view_get_model(GTK_TREE_VIEW(liste)) == NULL)
    {
        for (i = 0; i < COLUMNS_VOL; i++)
        {
            renderer = gtk_cell_renderer_text_new();
            column = gtk_tree_view_column_new_with_attributes(titres[i], renderer, "text", i, NULL);
            gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
        }
    }

    /* 2. le modele : 7 colonnes de texte */
    store = gtk_list_store_new(COLUMNS_VOL, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);

    /* 3. une ligne du fichier = une ligne du modele */
    f = fopen(file_vols, "r");
    if (f != NULL)
    {
        while (fscanf(f, "%19s %29s %29s %d %d %d %d %d %lf",
                      v.num_vol, v.depart, v.destination,
                      &v.date_vol.jour, &v.date_vol.mois, &v.date_vol.annee,
                      &v.heure_dep, &v.heure_arr, &v.prix_base) == 9)
        {
            /* strstr(x, y) : NULL si le texte y n'est pas dans x */
            if (strstr(v.depart, depart) != NULL
                && strstr(v.destination, destination) != NULL
                && heures_avant_vol(v) > 0)
            {
                sprintf(date, "%02d/%02d/%04d", v.date_vol.jour, v.date_vol.mois, v.date_vol.annee);
                sprintf(heure_dep, "%02d:%02d", v.heure_dep / 100, v.heure_dep % 100);
                sprintf(heure_arr, "%02d:%02d", v.heure_arr / 100, v.heure_arr % 100);
                sprintf(prix, "%.3lf", v.prix_base);

                gtk_list_store_append(store, &iter);
                gtk_list_store_set(store, &iter, VOL_NUM, v.num_vol, VOL_DEPART, v.depart,
                                   VOL_DESTINATION, v.destination, VOL_DATE, date,
                                   VOL_HEURE_DEP, heure_dep, VOL_HEURE_ARR, heure_arr,
                                   VOL_PRIX, prix, -1);
            }
        }
        fclose(f);
    }

    /* 4. donner le modele a la treeview */
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
}
