/* vol.c - Module Gestion des vols */
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <time.h>
#include "vol.h"
#include "ecrans.h"
#include "support.h"
#include "outils.h"
#include <gtk/gtk.h>

/* ====================== Conversions et controles ===================== */

int lire_date(const char *s, Date *d)
{
    int jours[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    char reste;

    if (sscanf(s, "%d/%d/%d%c", &d->jour, &d->mois, &d->annee, &reste) != 3)
        return 0;
    if (d->annee < 2000 || d->annee > 2100 || d->mois < 1 || d->mois > 12)
        return 0;
    if ((d->annee % 4 == 0 && d->annee % 100 != 0) || d->annee % 400 == 0)
        jours[1] = 29;
    return d->jour >= 1 && d->jour <= jours[d->mois - 1];
}

int lire_heure(const char *s, Heure *h)
{
    char reste;

    if (sscanf(s, "%d:%d%c", &h->h, &h->m, &reste) != 2)
        return 0;
    return h->h >= 0 && h->h <= 23 && h->m >= 0 && h->m <= 59;
}

int calculer_duree(Heure dep, Heure arr)
{
    return (arr.h * 60 + arr.m) - (dep.h * 60 + dep.m);
}

/* Code IATA correspondant a une ville proposee dans l'interface */
static const char *aeroport_de(const char *ville)
{
    const char *v[] = {"Tunis", "Djerba", "Monastir", "Paris", "Rome", "Lyon"};
    const char *c[] = {"TUN",   "DJE",    "MIR",      "CDG",   "FCO",  "LYS"};
    int i;

    for (i = 0; i < 6; i++)
        if (strcmp(ville, v[i]) == 0)
            return c[i];
    return "";
}

static int ville_tunisienne(const char *v)
{
    return !strcmp(v, "Tunis") || !strcmp(v, "Djerba") || !strcmp(v, "Monastir");
}

/* 0 seulement si le module aeroports declare cet aeroport non ouvert.
   Format de son fichier : code|nom|ville|pays|pistes|statut|capacite */
static int aeroport_ouvert(const char *code)
{
    FILE *f = fopen(FICHIER_AEROS_V, "r");
    char ligne[256], c[4], statut[16];
    int ouvert = 1;

    if (f == NULL)
        return 1;
    while (fgets(ligne, sizeof ligne, f) != NULL)
        if (sscanf(ligne, "%3[^|]|%*[^|]|%*[^|]|%*[^|]|%*[^|]|%15[^|]",
                   c, statut) == 2 && strcmp(c, code) == 0)
            ouvert = (strcmp(statut, "Ouvert") == 0);
    fclose(f);
    return ouvert;
}

/* Numero : 2 majuscules puis 3 ou 4 chiffres */
static int numero_valide(const char *n)
{
    int i, l = strlen(n);

    if (l < 5 || l > 6 || !isupper((unsigned char)n[0]) || !isupper((unsigned char)n[1]))
        return 0;
    for (i = 2; i < l; i++)
        if (!isdigit((unsigned char)n[i]))
            return 0;
    return 1;
}

int verifier_vol(Vol v, char *msg)
{
    if (!numero_valide(v.numero))
        strcpy(msg, "Numéro invalide (ex : CA101).");
    else if (v.ville_dep[0] == '\0' || v.destination[0] == '\0')
        strcpy(msg, "Choisissez la ville de départ et la destination.");
    else if (strcmp(v.ville_dep, v.destination) == 0)
        strcpy(msg, "La destination doit être différente du départ.");
    else if (strcmp(v.aero_dep, aeroport_de(v.ville_dep)) != 0)
        strcpy(msg, "L'aéroport de départ ne correspond pas à la ville.");
    else if (strcmp(v.aero_arr, aeroport_de(v.destination)) != 0)
        strcpy(msg, "L'aéroport d'arrivée ne correspond pas à la destination.");
    else if (!aeroport_ouvert(v.aero_dep) || !aeroport_ouvert(v.aero_arr))
        strcpy(msg, "Un des aéroports n'est pas ouvert.");
    else if (calculer_duree(v.depart, v.arrivee) <= 0)
        strcpy(msg, "L'arrivée doit être postérieure au départ.");
    else if (v.nb_passagers < 1)
        strcpy(msg, "Indiquez le nombre de passagers prévus.");
    else if (v.prix <= 0)
        strcpy(msg, "Le prix doit être un nombre positif.");
    else if (v.international ==
             (ville_tunisienne(v.ville_dep) && ville_tunisienne(v.destination)))
        strcpy(msg, "La case « Vol international » ne correspond pas au trajet.");
    else
        return 1;
    return 0;
}

static int date_passee(Date d)
{
    time_t t = time(NULL);
    struct tm *a = localtime(&t);
    long jour = d.annee * 10000L + d.mois * 100 + d.jour;
    long auj  = (a->tm_year + 1900) * 10000L + (a->tm_mon + 1) * 100 + a->tm_mday;

    return jour < auj;
}

/* ============================= Fichier ============================== */

int lire_vol(void *flux, Vol *v)
{
    char ligne[256];
    long millimes;
    int n;

    do                                      /* sauter les lignes vides */
        if (fgets(ligne, sizeof ligne, (FILE *)flux) == NULL)
            return 0;
    while (strspn(ligne, " \t\r\n") == strlen(ligne));

    v->repas = 0;                           /* anciens vols : pas d'option */
    v->bagage = 0;
    n = sscanf(ligne,
               "%9s %19s %19s %d/%d/%d %3s %3s %d:%d %d:%d %d %9s %d %ld %d %d %d %d",
               v->numero, v->ville_dep, v->destination,
               &v->date.jour, &v->date.mois, &v->date.annee,
               v->aero_dep, v->aero_arr,
               &v->depart.h, &v->depart.m, &v->arrivee.h, &v->arrivee.m,
               &v->duree, v->avion, &v->nb_passagers, &millimes,
               &v->statut, &v->international, &v->repas, &v->bagage);
    if (n < 18)
        return 0;
    v->prix = millimes / 1000.0f;   /* entier : independant de la locale */
    return 1;
}

static void ecrire_vol(FILE *f, Vol v)
{
    fprintf(f, "%s %s %s %02d/%02d/%04d %s %s %02d:%02d %02d:%02d %d %s %d %ld %d %d %d %d\n",
            v.numero, v.ville_dep, v.destination,
            v.date.jour, v.date.mois, v.date.annee,
            v.aero_dep, v.aero_arr,
            v.depart.h, v.depart.m, v.arrivee.h, v.arrivee.m,
            v.duree, v.avion, v.nb_passagers, (long)(v.prix * 1000 + 0.5f),
            v.statut, v.international, v.repas, v.bagage);
}

int chercher_vol(const char *fichier, const char *numero, Vol *v)
{
    FILE *f = fopen(fichier, "r");
    Vol x;

    if (f == NULL)
        return 0;
    while (lire_vol(f, &x))
        if (strcmp(x.numero, numero) == 0)
        {
            if (v != NULL)
                *v = x;
            fclose(f);
            return 1;
        }
    fclose(f);
    return 0;
}

/* Recopie le fichier en remplacant (nouveau != NULL) ou en supprimant
   le vol 'numero'. Retourne 1 si le vol a ete trouve. */
static int reecrire(const char *fichier, const char *numero, const Vol *nouveau)
{
    FILE *f = fopen(fichier, "r");
    FILE *t;
    Vol x;
    int trouve = 0;

    if (f == NULL)
        return 0;
    t = fopen(FICHIER_VOLS_TMP, "w");
    if (t == NULL)
    {
        fclose(f);
        return 0;
    }
    while (lire_vol(f, &x))
    {
        if (strcmp(x.numero, numero) != 0)
            ecrire_vol(t, x);
        else
        {
            trouve = 1;
            if (nouveau != NULL)
                ecrire_vol(t, *nouveau);
        }
    }
    fclose(f);
    if (fclose(t) != 0 || rename(FICHIER_VOLS_TMP, fichier) != 0)
        return 0;
    return trouve;
}

/* Controles communs a l'ajout et a la modification */
static int preparer_vol(Vol *v, char *msg)
{
    if (!verifier_vol(*v, msg))
        return 0;
    v->duree = calculer_duree(v->depart, v->arrivee);
    if (v->statut == VOL_ANNULE)
        strcpy(v->avion, "-");              /* annulation : avion libere */
    else if (strcmp(v->avion, "-") != 0 && !avion_utilisable(*v, v->avion, msg))
        return 0;
    return 1;
}

int ajouter_vol(const char *fichier, Vol v, char *msg)
{
    FILE *f;

    if (!preparer_vol(&v, msg))
        return 0;
    if (date_passee(v.date))
    {
        strcpy(msg, "La date du vol est déjà passée.");
        return 0;
    }
    if (chercher_vol(fichier, v.numero, NULL))
    {
        strcpy(msg, "Ce numéro de vol existe déjà.");
        return 0;
    }
    f = fopen(fichier, "a");
    if (f == NULL)
    {
        strcpy(msg, "Impossible d'ouvrir le fichier des vols.");
        return 0;
    }
    ecrire_vol(f, v);
    fclose(f);
    strcpy(msg, "Vol ajouté avec succès.");
    return 1;
}

int modifier_vol(const char *fichier, Vol v, char *msg)
{
    if (!preparer_vol(&v, msg))
        return 0;
    if (!reecrire(fichier, v.numero, &v))
    {
        strcpy(msg, "Vol introuvable ou erreur de fichier.");
        return 0;
    }
    strcpy(msg, "Vol modifié avec succès.");
    return 1;
}

int supprimer_vol(const char *fichier, const char *numero, char *msg)
{
    if (!reecrire(fichier, numero, NULL))
    {
        strcpy(msg, "Vol introuvable ou erreur de fichier.");
        return 0;
    }
    strcpy(msg, "Vol supprimé.");
    return 1;
}

/* ====================== Recherche / filtrage ======================== */

int filtrer_vols(const char *fichier, const char *resultat,
                 const char *dep, const char *dest, const char *date,
                 int seulement_programmes)
{
    FILE *f, *r;
    Vol v;
    Date d;
    int nb = 0;
    int avec_date = (date[0] != '\0') && lire_date(date, &d);

    r = fopen(resultat, "w");
    if (r == NULL)
        return -1;
    f = fopen(fichier, "r");
    if (f != NULL)
    {
        while (lire_vol(f, &v))
        {
            if (dep[0] != '\0' && strcasecmp(v.ville_dep, dep) != 0)
                continue;
            if (dest[0] != '\0' && strcasecmp(v.destination, dest) != 0)
                continue;
            if (avec_date && (v.date.jour != d.jour || v.date.mois != d.mois
                              || v.date.annee != d.annee))
                continue;
            if (seulement_programmes && v.statut != VOL_PROGRAMME)
                continue;
            ecrire_vol(r, v);
            nb++;
        }
        fclose(f);
    }
    fclose(r);
    return nb;
}

/* ======================= Affectation d'avion ======================== */

/* Capacite d'un avion operationnel ; -1 introuvable, -2 non operationnel.
   Ligne : immat constructeur modele capacite annee type etat ... */
static int capacite_avion(const char *immat)
{
    FILE *f = fopen(FICHIER_AVIONS_V, "r");
    char ligne[256], im[10], etat[20];
    int cap, res = -1;

    if (f == NULL)
        return -1;
    while (fgets(ligne, sizeof ligne, f) != NULL)
        if (sscanf(ligne, "%9s %*s %*s %d %*d %*d %19s", im, &cap, etat) == 3
            && strcmp(im, immat) == 0)
            res = strcmp(etat, "Operationnel") == 0 ? cap : -2;
    fclose(f);
    return res;
}

/* 1 si l'avion est deja pris par un autre vol sur le meme creneau */
static int avion_occupe(Vol v, const char *immat)
{
    FILE *f = fopen(FICHIER_VOLS, "r");
    Vol x;
    int occupe = 0;

    if (f == NULL)
        return 0;
    while (lire_vol(f, &x))
        if (strcmp(x.numero, v.numero) != 0 && strcmp(x.avion, immat) == 0
            && x.statut == VOL_PROGRAMME
            && x.date.jour == v.date.jour && x.date.mois == v.date.mois
            && x.date.annee == v.date.annee
            && calculer_duree(v.depart, x.arrivee) > 0
            && calculer_duree(x.depart, v.arrivee) > 0)
            occupe = 1;
    fclose(f);
    return occupe;
}

int avion_utilisable(Vol v, const char *immat, char *msg)
{
    int cap = capacite_avion(immat);

    if (cap == -1)
        strcpy(msg, "Avion introuvable.");
    else if (cap == -2)
        strcpy(msg, "Cet avion n'est pas opérationnel.");
    else if (cap < v.nb_passagers)
        sprintf(msg, "Capacité insuffisante (%d places).", cap);
    else if (avion_occupe(v, immat))
        strcpy(msg, "Avion déjà affecté sur ce créneau.");
    else
        return 1;
    return 0;
}

int avions_pour_vol(Vol v, char liste[][10], int max)
{
    FILE *f = fopen(FICHIER_AVIONS_V, "r");
    char ligne[256], im[10], msg[100];
    int n = 0;

    if (f == NULL)
        return 0;
    while (n < max && fgets(ligne, sizeof ligne, f) != NULL)
        if (sscanf(ligne, "%9s", im) == 1 && avion_utilisable(v, im, msg))
            strcpy(liste[n++], im);
    fclose(f);
    return n;
}

int affecter_avion(const char *fichier, const char *numero,
                   const char *immat, char *msg)
{
    Vol v;

    if (!chercher_vol(fichier, numero, &v))
        strcpy(msg, "Enregistrez d'abord le vol (bouton Ajouter).");
    else if (v.statut == VOL_ANNULE)
        strcpy(msg, "Impossible : ce vol est annulé.");
    else if (immat[0] == '\0')
        strcpy(msg, "Choisissez un avion dans la liste.");
    else if (avion_utilisable(v, immat, msg))
    {
        strcpy(v.avion, immat);
        if (reecrire(fichier, numero, &v))
        {
            sprintf(msg, "Avion %s affecté au vol %s.", immat, numero);
            return 1;
        }
        strcpy(msg, "Erreur d'écriture du fichier.");
    }
    return 0;
}


/* ############################ INTERFACE GTK ############################ */

enum { C_NUM, C_DEP, C_DEST, C_DATE, C_HDEP, C_HARR, C_DUREE,
       C_AVION, C_PASS, C_PRIX, C_STATUT, NB_COL };

static char vol_passager[10] = "";   /* vol selectionne par le passager */

static void message(GtkWidget *w, char *texte, int succes)
{
    afficher_message(w, "MMlabelSuccesVols", "MMlabelErreurVols", texte, succes);
}

static void ecrire_label(GtkWidget *w, char *nom, const char *texte)
{
    gtk_label_set_text(GTK_LABEL(lookup_widget(w, nom)), texte);
}

/* ============================ Tableaux ============================== */

/* Remplit un treeview avec les vols d'un fichier */
static void afficher_vols(GtkWidget *tree, const char *fichier)
{
    const char *titres[NB_COL] = {"Vol", "Départ", "Destination", "Date",
        "H. départ", "H. arrivée", "Durée", "Avion", "Passagers",
        "Prix (DT)", "Statut"};
    GtkListStore *s;
    GtkTreeIter it;
    FILE *f;
    Vol v;
    int i;

    if (gtk_tree_view_get_column(GTK_TREE_VIEW(tree), 0) == NULL)
    {
        for (i = 0; i < NB_COL; i++)    /* colonnes creees une seule fois */
            gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1,
                titres[i], gtk_cell_renderer_text_new(), "text", i, NULL);
        gtk_tree_view_set_rules_hint(GTK_TREE_VIEW(tree), TRUE);
    }

    s = gtk_list_store_new(NB_COL,
            G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
            G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
            G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    f = fopen(fichier, "r");
    if (f != NULL)
    {
        while (lire_vol(f, &v))
        {
            char date[40], hd[24], ha[24], du[24], nb[16], prix[20];

            sprintf(date, "%02d/%02d/%04d", v.date.jour, v.date.mois, v.date.annee);
            sprintf(hd, "%02d:%02d", v.depart.h, v.depart.m);
            sprintf(ha, "%02d:%02d", v.arrivee.h, v.arrivee.m);
            sprintf(du, "%dh%02d", v.duree / 60, v.duree % 60);
            sprintf(nb, "%d", v.nb_passagers);
            sprintf(prix, "%.3f", v.prix);
            gtk_list_store_append(s, &it);
            gtk_list_store_set(s, &it, C_NUM, v.numero, C_DEP, v.ville_dep,
                C_DEST, v.destination, C_DATE, date, C_HDEP, hd, C_HARR, ha,
                C_DUREE, du, C_AVION, v.avion, C_PASS, nb, C_PRIX, prix,
                C_STATUT, v.statut == VOL_PROGRAMME ? "Programmé" : "Annulé", -1);
        }
        fclose(f);
    }
    gtk_tree_view_set_model(GTK_TREE_VIEW(tree), GTK_TREE_MODEL(s));
    g_object_unref(s);
}

/* ============================ Formulaire ============================ */

/* Liste deroulante des avions : ceux qui conviennent au vol v */
static void remplir_avions(GtkWidget *w, Vol v)
{
    GtkComboBox *c = GTK_COMBO_BOX(lookup_widget(w, "MMcomboAvion"));
    char liste[MAX_AVIONS][10];
    int i, n;

    gtk_list_store_clear(GTK_LIST_STORE(gtk_combo_box_get_model(c)));
    n = avions_pour_vol(v, liste, MAX_AVIONS);
    for (i = 0; i < n; i++)
        gtk_combo_box_append_text(c, liste[i]);
}

/* Lit le formulaire ; 0 si un champ est mal ecrit */
static int lire_formulaire(GtkWidget *w, Vol *v)
{
    char date[20], hd[10], ha[10], prix[20], *fin, *p;

    memset(v, 0, sizeof *v);
    lire_texte(w, "MMentryNumVol", v->numero, sizeof v->numero);
    lire_combo(w, "MMcomboVilleDep", v->ville_dep, sizeof v->ville_dep);
    lire_combo(w, "MMcomboDest", v->destination, sizeof v->destination);
    lire_combo(w, "MMcomboAeroDep", v->aero_dep, sizeof v->aero_dep);
    lire_combo(w, "MMcomboAeroArr", v->aero_arr, sizeof v->aero_arr);
    lire_combo(w, "MMcomboAvion", v->avion, sizeof v->avion);
    if (v->avion[0] == '\0')
        strcpy(v->avion, "-");

    lire_texte(w, "MMentryDate", date, sizeof date);
    if (!lire_date(date, &v->date))
    {
        message(w, "Date invalide (format jj/mm/aaaa).", 0);
        return 0;
    }
    lire_texte(w, "MMentryHeureDep", hd, sizeof hd);
    lire_texte(w, "MMentryHeureArr", ha, sizeof ha);
    if (!lire_heure(hd, &v->depart) || !lire_heure(ha, &v->arrivee))
    {
        message(w, "Heure invalide (format hh:mm).", 0);
        return 0;
    }
    lire_texte(w, "MMentryPrix", prix, sizeof prix);
    for (p = prix; *p != '\0'; p++)
        if (*p == ',')
            *p = '.';
    v->prix = g_ascii_strtod(prix, &fin);
    if (*fin != '\0' || !(v->prix > 0 && v->prix < 1000000))
    {
        message(w, "Prix invalide.", 0);
        return 0;
    }
    v->nb_passagers = lire_spin(w, "MMspinNbPass");
    v->statut = lire_toggle(w, "MMradioAnnule") ? VOL_ANNULE : VOL_PROGRAMME;
    v->international = lire_toggle(w, "MMcheckInternational");
    v->repas = lire_toggle(w, "MMcheckRepas");
    v->bagage = lire_toggle(w, "MMcheckBagage");
    return 1;
}

static void remplir_formulaire(GtkWidget *w, Vol v)
{
    char t[40];

    ecrire_texte(w, "MMentryNumVol", v.numero);
    choisir_combo(w, "MMcomboVilleDep", v.ville_dep);
    choisir_combo(w, "MMcomboDest", v.destination);
    choisir_combo(w, "MMcomboAeroDep", v.aero_dep);
    choisir_combo(w, "MMcomboAeroArr", v.aero_arr);
    sprintf(t, "%02d/%02d/%04d", v.date.jour, v.date.mois, v.date.annee);
    ecrire_texte(w, "MMentryDate", t);
    sprintf(t, "%02d:%02d", v.depart.h, v.depart.m);
    ecrire_texte(w, "MMentryHeureDep", t);
    sprintf(t, "%02d:%02d", v.arrivee.h, v.arrivee.m);
    ecrire_texte(w, "MMentryHeureArr", t);
    sprintf(t, "%dh%02d", v.duree / 60, v.duree % 60);
    ecrire_texte(w, "MMentryDuree", t);
    sprintf(t, "%.3f", v.prix);
    ecrire_texte(w, "MMentryPrix", t);
    ecrire_spin(w, "MMspinNbPass", v.nb_passagers);
    ecrire_toggle(w, v.statut == VOL_ANNULE ? "MMradioAnnule" : "MMradioProgramme", 1);
    ecrire_toggle(w, "MMcheckInternational", v.international);
    ecrire_toggle(w, "MMcheckRepas", v.repas);
    ecrire_toggle(w, "MMcheckBagage", v.bagage);
    remplir_avions(w, v);
    choisir_combo(w, "MMcomboAvion", v.avion);
}

void vols_actualiser(GtkWidget *w)
{
    Vol vide;

    memset(&vide, 0, sizeof vide);
    gtk_editable_set_editable(GTK_EDITABLE(lookup_widget(w, "MMentryDuree")), FALSE);
    afficher_vols(lookup_widget(w, "MMtreeVols"), FICHIER_VOLS);
    remplir_avions(w, vide);
}

void vols_vider(GtkWidget *w)
{
    char *entrees[] = {"MMentryNumVol", "MMentryDate", "MMentryHeureDep",
                       "MMentryHeureArr", "MMentryDuree", "MMentryPrix"};
    char *combos[] = {"MMcomboVilleDep", "MMcomboDest", "MMcomboAeroDep",
                      "MMcomboAeroArr"};
    Vol vide;
    int i;

    for (i = 0; i < 6; i++)
        ecrire_texte(w, entrees[i], "");
    for (i = 0; i < 4; i++)
        gtk_combo_box_set_active(GTK_COMBO_BOX(lookup_widget(w, combos[i])), -1);
    ecrire_spin(w, "MMspinNbPass", 0);
    ecrire_toggle(w, "MMradioProgramme", 1);
    ecrire_toggle(w, "MMcheckInternational", 0);
    ecrire_toggle(w, "MMcheckRepas", 0);
    ecrire_toggle(w, "MMcheckBagage", 0);
    memset(&vide, 0, sizeof vide);
    remplir_avions(w, vide);
    message(w, "", 1);
}

/* ============================== CRUD ================================ */

static void enregistrer(GtkWidget *w, int ajout)
{
    Vol v;
    char msg[100];
    int ok;

    if (!lire_formulaire(w, &v))
        return;
    ok = ajout ? ajouter_vol(FICHIER_VOLS, v, msg)
               : modifier_vol(FICHIER_VOLS, v, msg);
    if (ok)
    {
        afficher_vols(lookup_widget(w, "MMtreeVols"), FICHIER_VOLS);
        chercher_vol(FICHIER_VOLS, v.numero, &v);
        remplir_formulaire(w, v);        /* affiche la duree calculee */
    }
    message(w, msg, ok);
}

void vols_ajouter(GtkWidget *w)  { enregistrer(w, 1); }
void vols_modifier(GtkWidget *w) { enregistrer(w, 0); }

void vols_supprimer(GtkWidget *w)
{
    char num[10], msg[100];
    GtkWidget *d;
    int rep, ok;

    lire_texte(w, "MMentryNumVol", num, sizeof num);
    if (!chercher_vol(FICHIER_VOLS, num, NULL))
    {
        message(w, "Vol introuvable : double-cliquez sur un vol.", 0);
        return;
    }
    d = gtk_message_dialog_new(GTK_WINDOW(gtk_widget_get_toplevel(w)),
            GTK_DIALOG_MODAL, GTK_MESSAGE_QUESTION, GTK_BUTTONS_NONE,
            "Supprimer le vol %s ?", num);
    /* boutons en francais (GTK_BUTTONS_YES_NO les affiche en anglais) */
    gtk_dialog_add_buttons(GTK_DIALOG(d), "Non", GTK_RESPONSE_NO,
                           "Oui", GTK_RESPONSE_YES, NULL);
    rep = gtk_dialog_run(GTK_DIALOG(d));
    gtk_widget_destroy(d);
    if (rep != GTK_RESPONSE_YES)
        return;
    ok = supprimer_vol(FICHIER_VOLS, num, msg);
    if (ok)
    {
        vols_vider(w);
        afficher_vols(lookup_widget(w, "MMtreeVols"), FICHIER_VOLS);
    }
    message(w, msg, ok);
}

void vols_affecter(GtkWidget *w)
{
    char num[10], immat[10], msg[100];
    int ok;

    lire_texte(w, "MMentryNumVol", num, sizeof num);
    lire_combo(w, "MMcomboAvion", immat, sizeof immat);
    ok = affecter_avion(FICHIER_VOLS, num, immat, msg);
    if (ok)
        afficher_vols(lookup_widget(w, "MMtreeVols"), FICHIER_VOLS);
    message(w, msg, ok);
}

/* Numero du vol a la ligne 'path' d'un tableau */
static int numero_ligne(GtkWidget *tree, GtkTreePath *path, char *num)
{
    GtkTreeModel *m = gtk_tree_view_get_model(GTK_TREE_VIEW(tree));
    GtkTreeIter it;
    gchar *t;

    if (m == NULL || !gtk_tree_model_get_iter(m, &it, path))
        return 0;
    gtk_tree_model_get(m, &it, C_NUM, &t, -1);
    g_strlcpy(num, t, 10);
    g_free(t);
    return 1;
}

void vols_choisir(GtkWidget *tree, GtkTreePath *path)
{
    char num[10];
    Vol v;

    if (numero_ligne(tree, path, num) && chercher_vol(FICHIER_VOLS, num, &v))
    {
        remplir_formulaire(tree, v);
        changer_onglet(tree, "MMnotebookVols", 0);  /* onglet 0 = Informations du vol */
        message(tree, "Vol sélectionné.", 1);
    }
}

/* ============================= Filtrage ============================= */

void vols_filtrer(GtkWidget *w)
{
    char dep[20], dest[20], date[20], msg[100];
    Date d;
    int n;

    lire_texte(w, "MMentryFiltreDep", dep, sizeof dep);
    lire_texte(w, "MMentryFiltreDest", dest, sizeof dest);
    lire_texte(w, "MMentryFiltreDate", date, sizeof date);
    if (date[0] != '\0' && !lire_date(date, &d))
    {
        message(w, "Date invalide (format jj/mm/aaaa).", 0);
        return;
    }
    n = filtrer_vols(FICHIER_VOLS, FICHIER_RECHERCHE, dep, dest, date, 0);
    if (n < 0)
    {
        message(w, "Erreur d'écriture du fichier de recherche.", 0);
        return;
    }
    afficher_vols(lookup_widget(w, "MMtreeVols"), FICHIER_RECHERCHE);
    sprintf(msg, "%d vol(s) trouvé(s).", n);
    message(w, msg, n > 0);
}

void vols_reset(GtkWidget *w)
{
    ecrire_texte(w, "MMentryFiltreDep", "");
    ecrire_texte(w, "MMentryFiltreDest", "");
    ecrire_texte(w, "MMentryFiltreDate", "");
    afficher_vols(lookup_widget(w, "MMtreeVols"), FICHIER_VOLS);
    message(w, "", 1);
}

/* ========================== Espace passager ========================= */

static void vider_details(GtkWidget *w)
{
    char *labels[] = {"MMlabelDetVol", "MMlabelDetTrajet", "MMlabelDetDuree",
                      "MMlabelDetDepart", "MMlabelDetArrivee", "MMlabelDetPrix"};
    int i;

    for (i = 0; i < 6; i++)
        ecrire_label(w, labels[i], "-");
    vol_passager[0] = '\0';
}

void vols_rechercher(GtkWidget *w)
{
    char dep[20], dest[20], date[20], msg[100];
    Date d;
    int n;

    lire_combo(w, "MMcomboRechDepart", dep, sizeof dep);
    lire_combo(w, "MMcomboRechDest", dest, sizeof dest);
    lire_texte(w, "MMentryRechDate", date, sizeof date);
    if (date[0] != '\0' && !lire_date(date, &d))
    {
        ecrire_label(w, "MMlabelRechNb", "Date invalide (format jj/mm/aaaa).");
        return;
    }
    if (dep[0] != '\0' && strcmp(dep, dest) == 0)
    {
        ecrire_label(w, "MMlabelRechNb", "Choisissez deux villes différentes.");
        return;
    }
    vider_details(w);
    n = filtrer_vols(FICHIER_VOLS, FICHIER_RECHERCHE, dep, dest, date, 1);
    if (n < 0)
    {
        ecrire_label(w, "MMlabelRechNb", "Erreur d'écriture du fichier.");
        return;
    }
    afficher_vols(lookup_widget(w, "MMtreeRechVols"), FICHIER_RECHERCHE);
    sprintf(msg, "%d vol(s) trouvé(s).", n);
    ecrire_label(w, "MMlabelRechNb", msg);
}

void vols_reset_recherche(GtkWidget *w)
{
    GtkTreeView *t = GTK_TREE_VIEW(lookup_widget(w, "MMtreeRechVols"));

    gtk_combo_box_set_active(GTK_COMBO_BOX(lookup_widget(w, "MMcomboRechDepart")), -1);
    gtk_combo_box_set_active(GTK_COMBO_BOX(lookup_widget(w, "MMcomboRechDest")), -1);
    ecrire_texte(w, "MMentryRechDate", "");
    gtk_tree_view_set_model(t, NULL);
    vider_details(w);
    ecrire_label(w, "MMlabelRechNb", "Aucune recherche lancée");
}

void vols_details(GtkWidget *tree)
{
    GtkTreePath *path = NULL;
    char num[10], t[80];
    Vol v;

    gtk_tree_view_get_cursor(GTK_TREE_VIEW(tree), &path, NULL);
    if (path == NULL)
        return;
    if (numero_ligne(tree, path, num) && chercher_vol(FICHIER_VOLS, num, &v))
    {
        strcpy(vol_passager, v.numero);
        ecrire_label(tree, "MMlabelDetVol", v.numero);
        sprintf(t, "%s (%s) - %s (%s)", v.ville_dep, v.aero_dep,
                v.destination, v.aero_arr);
        ecrire_label(tree, "MMlabelDetTrajet", t);
        sprintf(t, "%dh%02d", v.duree / 60, v.duree % 60);
        ecrire_label(tree, "MMlabelDetDuree", t);
        sprintf(t, "%02d/%02d/%04d à %02d:%02d", v.date.jour, v.date.mois,
                v.date.annee, v.depart.h, v.depart.m);
        ecrire_label(tree, "MMlabelDetDepart", t);
        sprintf(t, "%02d:%02d", v.arrivee.h, v.arrivee.m);
        ecrire_label(tree, "MMlabelDetArrivee", t);
        sprintf(t, "%.3f DT", v.prix);
        ecrire_label(tree, "MMlabelDetPrix", t);
    }
    gtk_tree_path_free(path);
}

void vols_reserver(GtkWidget *w)
{
    if (vol_passager[0] == '\0')
        ecrire_label(w, "MMlabelRechNb", "Sélectionnez d'abord un vol.");
    else
        changer_onglet(w, "COMnotebookPassager", ONGLET_PASSAGER_RESERVER);
}
