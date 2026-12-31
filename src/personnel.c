/* personnel.c - Module "Gestion du personnel navigant"
   Ce fichier lit et ecrit les fichiers texte et remplit les TreeView.
   Les boutons (callbacks.c) appellent ces fonctions. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "personnel.h"

/* =====================================================================
   PETITS OUTILS
   "static" = fonction visible seulement dans ce fichier
   ===================================================================== */

/* fscanf("%s") s'arrete au premier espace : on remplace donc les espaces
   par _ avant d'ecrire. Un champ vide devient "-" pour ne pas decaler la ligne. */
void personnel_nettoyer(char ch[])
{
    int i;
    for (i = 0; ch[i] != '\0'; i++)
        if (ch[i] == ' ')
            ch[i] = '_';
    if (strlen(ch) == 0)
        strcpy(ch, "-");
}

/* L'inverse : pour afficher a l'utilisateur */
void personnel_embellir(char ch[])
{
    int i;
    if (strcmp(ch, "-") == 0)
        strcpy(ch, "");
    for (i = 0; ch[i] != '\0'; i++)
        if (ch[i] == '_')
            ch[i] = ' ';
}

/* "Monastir (MIR)" -> "MIR" : on garde le texte entre les parentheses */
void personnel_code_base(char ch[])
{
    int i = 0, j = 0;
    while (ch[i] != '\0' && ch[i] != '(')
        i++;
    if (ch[i] == '(')
    {
        i++;
        while (ch[i] != '\0' && ch[i] != ')')
        {
            ch[j] = ch[i];
            i++;
            j++;
        }
        ch[j] = '\0';
    }
}

/* 1 si "mot" se trouve dans "texte", sans tenir compte des majuscules */
static int contient(char texte[], char mot[])
{
    char t[100], m[100];
    int i;
    strncpy(t, texte, 99);  t[99] = '\0';
    strncpy(m, mot, 99);    m[99] = '\0';
    for (i = 0; t[i] != '\0'; i++) t[i] = tolower((unsigned char) t[i]);
    for (i = 0; m[i] != '\0'; i++) m[i] = tolower((unsigned char) m[i]);
    return strstr(t, m) != NULL;
}

/* Lit UNE ligne de personnel.txt. Retourne 1 si les 10 champs sont lus. */
static int lire_membre(FILE *f, Personnel *p)
{
    return fscanf(f, "%19s %29s %29s %19s %19s %19s %49s %d %d %59s",
                  p->matricule, p->nom, p->prenom, p->poste, p->base,
                  p->tel, p->email, &p->heures, &p->disponible, p->adresse) == 10;
}

/* Ecrit UNE ligne dans personnel.txt */
static void ecrire_membre(FILE *f, Personnel p)
{
    fprintf(f, "%s %s %s %s %s %s %s %d %d %s\n",
            p.matricule, p.nom, p.prenom, p.poste, p.base,
            p.tel, p.email, p.heures, p.disponible, p.adresse);
}

/* Lit une licence : matricule type jj/mm/aaaa */
static int lire_licence(FILE *f, Licence *l)
{
    return fscanf(f, "%19s %29s %d/%d/%d", l->matricule, l->type,
                  &l->expiration.jour, &l->expiration.mois,
                  &l->expiration.annee) == 5;
}

static void ecrire_licence(FILE *f, Licence l)
{
    fprintf(f, "%s %s %02d/%02d/%04d\n", l.matricule, l.type,
            l.expiration.jour, l.expiration.mois, l.expiration.annee);
}

/* Lit un vol. Le module vols peut ajouter des champs en fin de ligne :
   on lit donc la ligne entiere (fgets) puis les 10 premiers champs (sscanf). */
static int lire_vol(FILE *f, VolPersonnel *v)
{
    char ligne[300], avion[20], passagers[10];
    while (fgets(ligne, 300, f) != NULL)
    {
        if (sscanf(ligne, "%19s %9s %9s %11s %7s %11s %7s %19s %9s %19s",
                   v->num_vol, v->depart, v->arrivee, v->date_dep, v->heure_dep,
                   v->date_arr, v->heure_arr, avion, passagers, v->etat) == 10)
            return 1;
    }
    return 0;
}

/* Remplace l'ancien fichier par le fichier temporaire (voir atelier TreeView) */
static void remplacer_fichier(char fichier[])
{
    remove(fichier);
    rename(FICHIER_TMP, fichier);
}

/* Cree les colonnes du TreeView, une seule fois */
static void creer_colonnes(GtkWidget *liste, char *titres[], int n)
{
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    int i;

    if (gtk_tree_view_get_column(GTK_TREE_VIEW(liste), 0) != NULL)
        return;     /* les colonnes existent deja */

    for (i = 0; i < n; i++)
    {
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes(titres[i], renderer, "text", i, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
    }
}

/* =====================================================================
   1. GESTION DES MEMBRES
   ===================================================================== */

/* Cherche un membre par sa cle. S'il existe, ses infos sont copiees dans *p. */
int personnel_chercher(char matricule[], Personnel *p)
{
    Personnel m;
    int trouve = 0;
    FILE *f = fopen(FICHIER_PERSONNEL, "r");
    if (f != NULL)
    {
        while (!trouve && lire_membre(f, &m))
        {
            if (strcmp(m.matricule, matricule) == 0)
            {
                *p = m;
                trouve = 1;
            }
        }
        fclose(f);
    }
    return trouve;
}

/* 1 si ch ne contient que des lettres (espace, _ et - acceptes) */
static int est_un_nom(char ch[])
{
    int i;
    if (!isalpha((unsigned char) ch[0]))
        return 0;
    for (i = 0; ch[i] != '\0'; i++)
        if (!isalpha((unsigned char) ch[i]) && ch[i] != '_' && ch[i] != '-')
            return 0;
    return 1;
}

/* 1 si ch contient exactement n chiffres */
static int est_un_nombre(char ch[], int n)
{
    int i;
    if ((int) strlen(ch) != n)
        return 0;
    for (i = 0; i < n; i++)
        if (!isdigit((unsigned char) ch[i]))
            return 0;
    return 1;
}

/* Controles de saisie : remplit msg avec la premiere erreur trouvee */
int personnel_valider(Personnel p, char msg[])
{
    char *arobase = strchr(p.email, '@');   /* adresse du @ dans l'email */

    if (p.matricule[0] != 'N' || !est_un_nombre(p.matricule + 1, 4))
        strcpy(msg, "ID invalide : N suivi de 4 chiffres (ex. N0001).");
    else if (!est_un_nom(p.nom))
        strcpy(msg, "Nom invalide : lettres sans accent seulement.");
    else if (!est_un_nom(p.prenom))
        strcpy(msg, "Prenom invalide : lettres sans accent seulement.");
    else if (!est_un_nombre(p.tel, 8))
        strcpy(msg, "Telephone invalide : 8 chiffres.");
    else if (arobase == NULL || arobase == p.email || strchr(arobase, '.') == NULL)
        strcpy(msg, "Email invalide (ex. nom@mail.com).");
    else if (strcmp(p.poste, "-") == 0)
        strcpy(msg, "Choisissez une fonction.");
    else if (strcmp(p.base, "-") == 0)
        strcpy(msg, "Choisissez une base d'attache.");
    else
    {
        strcpy(msg, "");
        return 1;
    }
    return 0;
}

int personnel_ajouter(Personnel p)
{
    Personnel m;
    FILE *f;

    if (personnel_chercher(p.matricule, &m))
        return 0;                           /* unicite : le matricule existe deja */

    f = fopen(FICHIER_PERSONNEL, "a");      /* "a" = ajouter a la fin */
    if (f == NULL)
        return -1;
    ecrire_membre(f, p);
    fclose(f);
    return 1;
}

/* On recopie tout dans un fichier temporaire, en remplacant la bonne ligne */
int personnel_modifier(Personnel p)
{
    Personnel m;
    int trouve = 0;
    FILE *f, *g;

    f = fopen(FICHIER_PERSONNEL, "r");
    if (f == NULL)
        return -1;
    g = fopen(FICHIER_TMP, "w");
    if (g == NULL)
    {
        fclose(f);
        return -1;
    }
    while (lire_membre(f, &m))
    {
        if (strcmp(m.matricule, p.matricule) == 0)
        {
            ecrire_membre(g, p);            /* nouvelles valeurs */
            trouve = 1;
        }
        else
            ecrire_membre(g, m);            /* ligne inchangee */
    }
    fclose(f);
    fclose(g);
    remplacer_fichier(FICHIER_PERSONNEL);
    return trouve;
}

/* Efface les affectations et les licences d'un membre supprime */
static void supprimer_donnees_liees(char matricule[])
{
    Affectation a;
    Licence l;
    FILE *f, *g;

    f = fopen(FICHIER_AFFECTATIONS, "r");
    if (f != NULL)
    {
        g = fopen(FICHIER_TMP, "w");
        if (g != NULL)
        {
            while (fscanf(f, "%19s %19s %19s", a.matricule, a.num_vol, a.etat) == 3)
                if (strcmp(a.matricule, matricule) != 0)
                    fprintf(g, "%s %s %s\n", a.matricule, a.num_vol, a.etat);
            fclose(g);
        }
        fclose(f);
        if (g != NULL)
            remplacer_fichier(FICHIER_AFFECTATIONS);
    }

    f = fopen(FICHIER_LICENCES, "r");
    if (f != NULL)
    {
        g = fopen(FICHIER_TMP, "w");
        if (g != NULL)
        {
            while (lire_licence(f, &l))
                if (strcmp(l.matricule, matricule) != 0)
                    ecrire_licence(g, l);
            fclose(g);
        }
        fclose(f);
        if (g != NULL)
            remplacer_fichier(FICHIER_LICENCES);
    }
}

/* On recopie toutes les lignes SAUF celle a supprimer */
int personnel_supprimer(char matricule[])
{
    Personnel m;
    int trouve = 0;
    FILE *f, *g;

    f = fopen(FICHIER_PERSONNEL, "r");
    if (f == NULL)
        return -1;
    g = fopen(FICHIER_TMP, "w");
    if (g == NULL)
    {
        fclose(f);
        return -1;
    }
    while (lire_membre(f, &m))
    {
        if (strcmp(m.matricule, matricule) == 0)
            trouve = 1;
        else
            ecrire_membre(g, m);
    }
    fclose(f);
    fclose(g);
    remplacer_fichier(FICHIER_PERSONNEL);

    if (trouve)
        supprimer_donnees_liees(matricule);
    return trouve;
}

/* Affiche les membres. Un critere vide "" n'est pas pris en compte :
   personnel_afficher(liste, "", "", "", 0) affiche donc tout le monde. */
void personnel_afficher(GtkWidget *liste, char texte[], char poste[],
                        char base[], int dispo_seulement)
{
    char *titres[] = {"ID", "Nom", "Prenom", "Telephone", "Email",
                      "Fonction", "Base", "Heures", "Disponible"};
    GtkListStore *store;
    GtkTreeIter iter;
    Personnel p;
    FILE *f;

    creer_colonnes(liste, titres, 9);
    store = gtk_list_store_new(9, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING);

    f = fopen(FICHIER_PERSONNEL, "r");
    if (f != NULL)
    {
        while (lire_membre(f, &p))
        {
            /* continue = on passe au membre suivant */
            if (strcmp(texte, "") != 0 && !contient(p.matricule, texte)
                && !contient(p.nom, texte) && !contient(p.prenom, texte))
                continue;
            if (strcmp(poste, "") != 0 && strcmp(p.poste, poste) != 0)
                continue;
            if (strcmp(base, "") != 0 && strcmp(p.base, base) != 0)
                continue;
            if (dispo_seulement && !p.disponible)
                continue;

            personnel_embellir(p.nom);
            personnel_embellir(p.prenom);
            personnel_embellir(p.poste);
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter, 0, p.matricule, 1, p.nom, 2, p.prenom,
                               3, p.tel, 4, p.email, 5, p.poste, 6, p.base,
                               7, p.heures, 8, p.disponible ? "Oui" : "Non", -1);
        }
        fclose(f);
    }
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

/* =====================================================================
   2. AFFECTATIONS ET PLANNING
   ===================================================================== */

int personnel_vol_chercher(char num_vol[], VolPersonnel *v)
{
    VolPersonnel x;
    int trouve = 0;
    FILE *f = fopen(FICHIER_VOLS_LECTURE, "r");
    if (f != NULL)
    {
        while (!trouve && lire_vol(f, &x))
        {
            if (strcmp(x.num_vol, num_vol) == 0)
            {
                *v = x;
                trouve = 1;
            }
        }
        fclose(f);
    }
    return trouve;
}

/* Transforme "05/01/2027" "08:30" en un seul nombre : 202701050830.
   Le nombre le plus grand est la date la plus tardive : facile a comparer. */
static long long moment(char date[], char heure[])
{
    int j = 0, m = 0, a = 0, h = 0, mn = 0;
    sscanf(date, "%d/%d/%d", &j, &m, &a);
    sscanf(heure, "%d:%d", &h, &mn);
    return (((a * 100LL + m) * 100 + j) * 100 + h) * 100 + mn;
}

/* Le moment actuel, dans le meme format */
static long long moment_actuel(void)
{
    time_t t = time(NULL);
    struct tm *n = localtime(&t);
    return ((((n->tm_year + 1900) * 100LL + n->tm_mon + 1) * 100 + n->tm_mday) * 100
            + n->tm_hour) * 100 + n->tm_min;
}

/* Equipage maximum d'un vol :
   1 pilote, 1 copilote, 1 chef de cabine, 4 hotesses / stewards */
static int places_max(char poste[])
{
    if (strcmp(poste, "Hotesse_/_Steward") == 0)
        return 4;
    return 1;       /* Pilote, Copilote, Chef_de_Cabine */
}

/* Places encore libres sur un vol pour un poste donne */
int personnel_places_restantes(char num_vol[], char poste[])
{
    Affectation a;
    Personnel p;
    int occupees = 0;
    FILE *f = fopen(FICHIER_AFFECTATIONS, "r");
    if (f != NULL)
    {
        while (fscanf(f, "%19s %19s %19s", a.matricule, a.num_vol, a.etat) == 3)
        {
            if (strcmp(a.num_vol, num_vol) == 0 && strcmp(a.etat, "Confirmee") == 0
                && personnel_chercher(a.matricule, &p) && strcmp(p.poste, poste) == 0)
                occupees++;
        }
        fclose(f);
    }
    return places_max(poste) - occupees;
}

/* Verifie si le membre p peut etre affecte au vol v. Sinon, msg dit pourquoi. */
int personnel_vol_compatible(VolPersonnel v, Personnel p, char msg[])
{
    Affectation a;
    VolPersonnel autre;
    int ok = 1;
    FILE *f;

    if (!p.disponible)
    {
        strcpy(msg, "Vous etes declare indisponible.");
        return 0;
    }
    if (strcmp(v.etat, "Programme") != 0)
    {
        strcpy(msg, "Ce vol est annule.");
        return 0;
    }
    if (moment(v.date_dep, v.heure_dep) <= moment_actuel())
    {
        strcpy(msg, "Ce vol est deja parti.");
        return 0;
    }

    /* parcourir les vols deja confirmes de ce membre */
    f = fopen(FICHIER_AFFECTATIONS, "r");
    if (f != NULL)
    {
        while (ok && fscanf(f, "%19s %19s %19s", a.matricule, a.num_vol, a.etat) == 3)
        {
            if (strcmp(a.matricule, p.matricule) != 0 || strcmp(a.etat, "Confirmee") != 0)
                continue;
            if (strcmp(a.num_vol, v.num_vol) == 0)
            {
                strcpy(msg, "Vous etes deja affecte a ce vol.");
                ok = 0;
            }
            /* chevauchement : chacun part avant que l'autre soit arrive */
            else if (personnel_vol_chercher(a.num_vol, &autre)
                     && moment(v.date_dep, v.heure_dep) < moment(autre.date_arr, autre.heure_arr)
                     && moment(autre.date_dep, autre.heure_dep) < moment(v.date_arr, v.heure_arr))
            {
                sprintf(msg, "Conflit d'horaire avec le vol %s.", a.num_vol);
                ok = 0;
            }
        }
        fclose(f);
    }
    if (!ok)
        return 0;

    if (personnel_places_restantes(v.num_vol, p.poste) <= 0)
    {
        strcpy(msg, "Plus de place pour votre poste sur ce vol.");
        return 0;
    }
    strcpy(msg, "");
    return 1;
}

int personnel_affecter(char matricule[], char num_vol[], char msg[])
{
    Personnel p;
    VolPersonnel v;
    FILE *f;

    if (!personnel_chercher(matricule, &p))
    {
        strcpy(msg, "Membre introuvable.");
        return 0;
    }
    if (!personnel_vol_chercher(num_vol, &v))
    {
        strcpy(msg, "Vol introuvable.");
        return 0;
    }
    if (!personnel_vol_compatible(v, p, msg))
        return 0;                           /* msg est deja rempli */

    f = fopen(FICHIER_AFFECTATIONS, "a");
    if (f == NULL)
    {
        strcpy(msg, "Erreur : fichier des affectations.");
        return 0;
    }
    fprintf(f, "%s %s Confirmee\n", matricule, num_vol);
    fclose(f);
    sprintf(msg, "Affectation au vol %s confirmee.", num_vol);
    return 1;
}

/* Appelee par le module vols quand un vol est annule */
void personnel_liberer_vol(char num_vol[])
{
    Affectation a;
    FILE *f, *g;

    f = fopen(FICHIER_AFFECTATIONS, "r");
    if (f == NULL)
        return;
    g = fopen(FICHIER_TMP, "w");
    if (g == NULL)
    {
        fclose(f);
        return;
    }
    while (fscanf(f, "%19s %19s %19s", a.matricule, a.num_vol, a.etat) == 3)
    {
        if (strcmp(a.num_vol, num_vol) == 0)
            strcpy(a.etat, "Annulee");
        fprintf(g, "%s %s %s\n", a.matricule, a.num_vol, a.etat);
    }
    fclose(f);
    fclose(g);
    remplacer_fichier(FICHIER_AFFECTATIONS);
}

/* Vols que le membre p peut prendre. texte = numero ou ville, date = jj/mm/aaaa */
void personnel_afficher_vols(GtkWidget *liste, Personnel p, char texte[], char date[])
{
    char *titres[] = {"Vol", "Depart", "Arrivee", "Date", "Heure depart",
                      "Heure arrivee", "Places restantes"};
    GtkListStore *store;
    GtkTreeIter iter;
    VolPersonnel v;
    char msg[100];
    FILE *f;

    creer_colonnes(liste, titres, 7);
    store = gtk_list_store_new(7, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);

    f = fopen(FICHIER_VOLS_LECTURE, "r");
    if (f != NULL)
    {
        while (lire_vol(f, &v))
        {
            if (strcmp(texte, "") != 0 && !contient(v.num_vol, texte)
                && !contient(v.depart, texte) && !contient(v.arrivee, texte))
                continue;
            if (strcmp(date, "") != 0 && strcmp(v.date_dep, date) != 0)
                continue;
            if (!personnel_vol_compatible(v, p, msg))
                continue;

            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter, 0, v.num_vol, 1, v.depart, 2, v.arrivee,
                               3, v.date_dep, 4, v.heure_dep, 5, v.heure_arr,
                               6, personnel_places_restantes(v.num_vol, p.poste), -1);
        }
        fclose(f);
    }
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

/* Planning = vols confirmes du membre. Retourne le nombre de vols affiches. */
int personnel_afficher_planning(GtkWidget *liste, char matricule[])
{
    char *titres[] = {"Vol", "Depart", "Arrivee", "Date", "Heure depart",
                      "Heure arrivee", "Etat"};
    GtkListStore *store;
    GtkTreeIter iter;
    Affectation a;
    VolPersonnel v;
    int n = 0;
    FILE *f;

    creer_colonnes(liste, titres, 7);
    store = gtk_list_store_new(7, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);

    f = fopen(FICHIER_AFFECTATIONS, "r");
    if (f != NULL)
    {
        while (fscanf(f, "%19s %19s %19s", a.matricule, a.num_vol, a.etat) == 3)
        {
            if (strcmp(a.matricule, matricule) == 0 && strcmp(a.etat, "Confirmee") == 0
                && personnel_vol_chercher(a.num_vol, &v))
            {
                gtk_list_store_append(store, &iter);
                gtk_list_store_set(store, &iter, 0, v.num_vol, 1, v.depart, 2, v.arrivee,
                                   3, v.date_dep, 4, v.heure_dep, 5, v.heure_arr,
                                   6, a.etat, -1);
                n++;
            }
        }
        fclose(f);
    }
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
    return n;
}

/* =====================================================================
   3. STATISTIQUES
   ===================================================================== */

/* Les * permettent de "retourner" trois resultats a la fois */
void personnel_totaux(int *nb, int *heures, int *taux)
{
    Personnel p;
    int dispo = 0;
    FILE *f = fopen(FICHIER_PERSONNEL, "r");

    *nb = 0;
    *heures = 0;
    *taux = 0;
    if (f != NULL)
    {
        while (lire_membre(f, &p))
        {
            (*nb)++;
            *heures = *heures + p.heures;
            if (p.disponible)
                dispo++;
        }
        fclose(f);
    }
    if (*nb > 0)                            /* eviter la division par zero */
        *taux = dispo * 100 / *nb;
}

/* Taux = part des 30 prochains jours sans vol (1 vol = 1 jour occupe).
   Un membre indisponible a un taux de 0 %. */
int personnel_taux_disponibilite(Personnel p)
{
    Affectation a;
    VolPersonnel v;
    Date d;
    int occupes = 0, jours;
    FILE *f;

    if (!p.disponible)
        return 0;
    f = fopen(FICHIER_AFFECTATIONS, "r");
    if (f != NULL)
    {
        while (fscanf(f, "%19s %19s %19s", a.matricule, a.num_vol, a.etat) == 3)
        {
            if (strcmp(a.matricule, p.matricule) == 0 && strcmp(a.etat, "Confirmee") == 0
                && personnel_vol_chercher(a.num_vol, &v)
                && sscanf(v.date_dep, "%d/%d/%d", &d.jour, &d.mois, &d.annee) == 3)
            {
                jours = personnel_jours_restants(d);
                if (jours >= 0 && jours < 30)
                    occupes++;
            }
        }
        fclose(f);
    }
    if (occupes > 30)
        occupes = 30;
    return (30 - occupes) * 100 / 30;
}

void personnel_afficher_stat_membres(GtkWidget *liste)
{
    char *titres[] = {"ID", "Nom", "Prenom", "Heures de vol", "Taux de disponibilite"};
    GtkListStore *store;
    GtkTreeIter iter;
    Personnel p;
    char taux[10];
    FILE *f;

    creer_colonnes(liste, titres, 5);
    store = gtk_list_store_new(5, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_INT, G_TYPE_STRING);
    f = fopen(FICHIER_PERSONNEL, "r");
    if (f != NULL)
    {
        while (lire_membre(f, &p))
        {
            sprintf(taux, "%d %%", personnel_taux_disponibilite(p));  /* %% affiche % */
            personnel_embellir(p.nom);
            personnel_embellir(p.prenom);
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter, 0, p.matricule, 1, p.nom, 2, p.prenom,
                               3, p.heures, 4, taux, -1);
        }
        fclose(f);
    }
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

/* Compte ch : si elle est deja dans noms on fait +1, sinon on l'ajoute.
   Retourne la nouvelle taille du tableau. */
static int compter(char noms[50][20], int nb[50], int n, char ch[])
{
    int i = 0;
    while (i < n && strcmp(noms[i], ch) != 0)
        i++;
    if (i == n)                             /* pas trouvee */
    {
        if (n == 50)
            return n;                       /* tableau plein */
        strcpy(noms[n], ch);
        nb[n] = 0;
        n++;
    }
    nb[i]++;
    return n;
}

void personnel_afficher_repartition(GtkWidget *liste)
{
    char *titres[] = {"Critere", "Valeur", "Nombre"};
    char postes[50][20], bases[50][20];
    int nb_postes[50], nb_bases[50];
    int n1 = 0, n2 = 0, i;
    GtkListStore *store;
    GtkTreeIter iter;
    Personnel p;
    FILE *f;

    f = fopen(FICHIER_PERSONNEL, "r");
    if (f != NULL)
    {
        while (lire_membre(f, &p))
        {
            n1 = compter(postes, nb_postes, n1, p.poste);
            n2 = compter(bases, nb_bases, n2, p.base);
        }
        fclose(f);
    }

    creer_colonnes(liste, titres, 3);
    store = gtk_list_store_new(3, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    for (i = 0; i < n1; i++)
    {
        gtk_list_store_append(store, &iter);
        personnel_embellir(postes[i]);          /* _ -> espace */
        gtk_list_store_set(store, &iter, 0, "Fonction", 1, postes[i], 2, nb_postes[i], -1);
    }
    for (i = 0; i < n2; i++)
    {
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter, 0, "Base", 1, bases[i], 2, nb_bases[i], -1);
    }
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

/* =====================================================================
   4. LICENCES
   ===================================================================== */

int personnel_date_valide(Date d)
{
    int jours[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d.mois < 1 || d.mois > 12)
        return 0;
    if ((d.annee % 4 == 0 && d.annee % 100 != 0) || d.annee % 400 == 0)
        jours[1] = 29;                      /* annee bissextile */
    return d.jour >= 1 && d.jour <= jours[d.mois - 1];
}

/* Nombre de jours entre aujourd'hui et la date d */
int personnel_jours_restants(Date d)
{
    time_t t = time(NULL);
    struct tm auj = *localtime(&t);
    struct tm fin = auj;
    double jours;

    fin.tm_mday = d.jour;
    fin.tm_mon  = d.mois - 1;               /* janvier = 0 */
    fin.tm_year = d.annee - 1900;
    auj.tm_hour = fin.tm_hour = 12;         /* on compare midi avec midi */
    auj.tm_min  = fin.tm_min  = 0;
    auj.tm_sec  = fin.tm_sec  = 0;
    auj.tm_isdst = fin.tm_isdst = -1;

    jours = difftime(mktime(&fin), mktime(&auj)) / 86400;   /* 86400 s = 1 jour */
    return (int) (jours < 0 ? jours - 0.5 : jours + 0.5);   /* arrondi */
}

/* Remplit statut a partir du nombre de jours restants */
static void statut_licence(int jours, char statut[])
{
    if (jours < 0)
        strcpy(statut, "Expiree");
    else if (jours <= 30)
        strcpy(statut, "Expire bientot");
    else
        strcpy(statut, "Valide");
}

/* Si le membre a deja ce type de licence on change la date, sinon on ajoute */
int personnel_enregistrer_licence(Licence l)
{
    Personnel p;
    Licence x;
    int trouve = 0;
    FILE *f, *g;

    if (!personnel_chercher(l.matricule, &p))
        return 0;
    g = fopen(FICHIER_TMP, "w");
    if (g == NULL)
        return -1;
    f = fopen(FICHIER_LICENCES, "r");
    if (f != NULL)                          /* NULL la premiere fois : normal */
    {
        while (lire_licence(f, &x))
        {
            if (strcmp(x.matricule, l.matricule) == 0 && strcmp(x.type, l.type) == 0)
            {
                x = l;
                trouve = 1;
            }
            ecrire_licence(g, x);
        }
        fclose(f);
    }
    if (!trouve)
        ecrire_licence(g, l);
    fclose(g);
    remplacer_fichier(FICHIER_LICENCES);
    return 1;
}

/* statut : "" = tous, sinon "Valide", "Expire bientot" ou "Expiree" */
void personnel_afficher_licences(GtkWidget *liste, char texte[], char statut[])
{
    char *titres[] = {"ID", "Nom", "Licence", "Expiration", "Jours restants", "Statut"};
    GtkListStore *store;
    GtkTreeIter iter;
    Licence l;
    Personnel p;
    char date[40], st[20];
    int jours;
    FILE *f;

    creer_colonnes(liste, titres, 6);
    store = gtk_list_store_new(6, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING);
    f = fopen(FICHIER_LICENCES, "r");
    if (f != NULL)
    {
        while (lire_licence(f, &l))
        {
            if (!personnel_chercher(l.matricule, &p))
                strcpy(p.nom, "?");
            jours = personnel_jours_restants(l.expiration);
            statut_licence(jours, st);

            if (strcmp(texte, "") != 0 && !contient(l.matricule, texte)
                && !contient(p.nom, texte) && !contient(l.type, texte))
                continue;
            if (strcmp(statut, "") != 0 && strcmp(st, statut) != 0)
                continue;

            sprintf(date, "%02d/%02d/%04d", l.expiration.jour,
                    l.expiration.mois, l.expiration.annee);
            personnel_embellir(p.nom);
            personnel_embellir(l.type);
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter, 0, l.matricule, 1, p.nom, 2, l.type,
                               3, date, 4, jours, 5, st, -1);
        }
        fclose(f);
    }
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

void personnel_compter_alertes(int *expirees, int *bientot)
{
    Licence l;
    int jours;
    FILE *f = fopen(FICHIER_LICENCES, "r");

    *expirees = 0;
    *bientot = 0;
    if (f != NULL)
    {
        while (lire_licence(f, &l))
        {
            jours = personnel_jours_restants(l.expiration);
            if (jours < 0)
                (*expirees)++;
            else if (jours <= 30)
                (*bientot)++;
        }
        fclose(f);
    }
}
