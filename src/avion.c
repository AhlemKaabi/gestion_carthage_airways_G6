#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include "avion.h"

/* ================== Lire / ecrire une ligne ================== */

/* Lit un avion ; retourne 1 si la ligne est complete (18 valeurs) */
static int lire_avion(FILE *f, Avion *a)
{
    int n = fscanf(f, "%9s %19s %19s %d %d %d %19s %3s %d %d %d %d/%d/%d %d/%d/%d %d",
                   a->immatriculation, a->constructeur, a->modele,
                   &a->capacite, &a->annee_service, &a->type,
                   a->etat, a->aeroport_attache,
                   &a->wifi, &a->divertissement, &a->business,
                   &a->derniere_revision.jour, &a->derniere_revision.mois,
                   &a->derniere_revision.annee,
                   &a->prochaine_echeance.jour, &a->prochaine_echeance.mois,
                   &a->prochaine_echeance.annee,
                   &a->heures_vol);
    return n == 18;
}

static void ecrire_avion(FILE *f, Avion a)
{
    fprintf(f, "%s %s %s %d %d %d %s %s %d %d %d %02d/%02d/%04d %02d/%02d/%04d %d\n",
            a.immatriculation, a.constructeur, a.modele,
            a.capacite, a.annee_service, a.type,
            a.etat, a.aeroport_attache,
            a.wifi, a.divertissement, a.business,
            a.derniere_revision.jour, a.derniere_revision.mois, a.derniere_revision.annee,
            a.prochaine_echeance.jour, a.prochaine_echeance.mois, a.prochaine_echeance.annee,
            a.heures_vol);
}

/* ============================ CRUD ============================ */

/*******  CREATE ********/
int ajouter_avion(char *fichier, Avion a, char *message)
{
    FILE *f;
    Avion a_bf; // avion in base de fichier
    int trouver = 0;
    
    /* 1. controles de saisie */
    if (!verifier_avion(a, message))
        return 0;      /* message deja rempli par verifier_avion */

    /* 2. unicite */
    f = fopen(fichier, "r");
    if (f != NULL)
    {
        while (lire_avion(f, &a_bf))
        {
            if (strcmp(a.immatriculation, a_bf.immatriculation) == 0)
	        {
	        
	            trouver = 1; // already existe!
		        break; // break the read of the rest of the file
	        }
        }
	    fclose(f); // close the file after the read AKA after the end of the while loop
    }
    
    if (trouver)
    {
         strcpy(message, "Cette immatriculation existe deja.");
    	return 0; // already exist!
    }
    
    /* 3. ajout a la fin */
    f = fopen(fichier, "a");      /* "a" : (append )ajoute a la fin, cree le fichier si absent (we already checked with the while and the trouve) */ 
    if (f == NULL)
    {
        strcpy(message, "Erreur d'acces au fichier.");
        return -1; // problem opening the file
    }
    
    ecrire_avion(f, a);
    fclose(f);
    
    strcpy(message, "Avion ajoute avec succes.");
    
    return 1;
}

/* Modifier et supprimer : on recopie tout dans un fichier temporaire,
   en remplacant (ou en sautant) la ligne voulue, puis on renomme. */  
   
/*******  UPDATE ********/
int modifier_avion(char *fichier, char *immat, Avion nouv)
{
    FILE *f, *t;
    Avion x;
    int trouve = 0;

    f = fopen(fichier, "r");
    t = fopen(FICHIER_TMP, "w");
    if (f == NULL || t == NULL)
    {
        if (f) fclose(f);
        if (t) fclose(t);
        return -1;
    }
    while (lire_avion(f, &x)) // 
    {
        if (strcmp(x.immatriculation, immat) == 0) // str compare!!
        {
            ecrire_avion(t, nouv);   /* nouvelle version */
            trouve = 1;
        }
        else
            ecrire_avion(t, x);      /* ligne inchangee */
    }
    fclose(f);
    fclose(t);
    remove(fichier);
    rename(FICHIER_TMP, fichier);
    return trouve; // we just modified the avion line! if it is 1.
}

/*******  DELETE ********/
int supprimer_avion(char *fichier, char *immat)
{
    FILE *f, *t;
    Avion x;
    int trouve = 0;

    f = fopen(fichier, "r");
    t = fopen(FICHIER_TMP, "w");
    if (f == NULL || t == NULL)
    {
        if (f) fclose(f);
        if (t) fclose(t);
        return -1;
    }
    while (lire_avion(f, &x))
    {
        if (strcmp(x.immatriculation, immat) == 0)
            trouve = 1;         /* on ne la recopie pas = supprimee */
		// like we just passed that line !
        else
            ecrire_avion(t, x);
    }
    fclose(f);
    fclose(t);
    remove(fichier);
    rename(FICHIER_TMP, fichier);
    return trouve; // the done ! if it is 1.
}

/* ====================== Controles de saisie ====================== */

static int date_valide(Date d) // avoiding multiple definitions!!!! we make sure the function is only accessible by through this file !!!
{
    int jours[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d.annee % 4 == 0 && (d.annee % 100 != 0 || d.annee % 400 == 0))
        jours[1] = 29;                       /* annee bissextile */
    if (d.mois < 1 || d.mois > 12) return 0; // mois should be between 1 on 12 
    if (d.jour < 1 || d.jour > jours[d.mois - 1]) return 0; // the day should be between 1 and the number in the jours table !!
    return 1;
}

/* -1 si a < b, 0 si egales, 1 si a > b */
static int comparer_dates(Date a, Date b)
{
	/* Making sure the dates are logical a date a should be before date b*/
    long x = a.annee * 10000L + a.mois * 100 + a.jour;
    long y = b.annee * 10000L + b.mois * 100 + b.jour;
    if (x < y) return -1; 
    if (x > y) return 1;
    return 0;
}

static Date aujourdhui(void) // takes no parametrs !!
{
    /* Goal: We need to ask the system about tody's date !!*/

    Date d;
    time_t t = time(NULL); // time() comes from <time.h>
    // It returns the current time as one big number:
    // the number of seconds since 01/01/1970
    // time_t is the type made for that number.
    struct tm *now = localtime(&t); // strauct tm : declared in time.h
    // localtime splits the seconds (the returned number from time() ) into a readable date, in the machine’s time zone.
    d.jour  = now->tm_mday; 
    d.mois  = now->tm_mon + 1;       /* tm_mon va de 0 a 11 */
    d.annee = now->tm_year + 1900;   /* tm_year compte depuis 1900 */
    return d;
}

int verifier_avion(Avion a, char *message)
{
    int i;

    /* immatriculation : TS- suivi de 3 lettres majuscules */
    if (strlen(a.immatriculation) != 6 || strncmp(a.immatriculation, "TS-", 3) != 0)
    {
        strcpy(message, "Immatriculation : format TS-XXX attendu.");
        return 0;
    }
    for (i = 3; i < 6; i++)
        if (a.immatriculation[i] < 'A' || a.immatriculation[i] > 'Z')
        {
            strcpy(message, "Immatriculation : 3 lettres majuscules apres TS-.");
            return 0;
        }
    if (strlen(a.constructeur) == 0 || strlen(a.etat) == 0
        || strlen(a.aeroport_attache) == 0) // should not be vide!
    {
        strcpy(message, "Choisissez constructeur, etat et aeroport.");
        return 0;
    }
    if (strlen(a.modele) == 0 || strchr(a.modele, ' ') != NULL)
    {
        strcpy(message, "Modele obligatoire, sans espace (ex : A320neo).");
        return 0;
    }
    if (a.capacite < 10 || a.capacite > 500)
    {
        strcpy(message, "Capacite entre 10 et 500 places.");
        return 0;
    }
    if (a.annee_service < 1990 || a.annee_service > aujourdhui().annee)
    {
        strcpy(message, "Annee de mise en service invalide.");
        return 0;
    }
    if (!date_valide(a.derniere_revision) || !date_valide(a.prochaine_echeance))
    {
        strcpy(message, "Date de revision ou d'echeance invalide.");
        return 0;
    }
    if (comparer_dates(a.derniere_revision, aujourdhui()) > 0)
    {
        strcpy(message, "La derniere revision ne peut pas etre dans le futur.");
        return 0;
    }
    if (comparer_dates(a.prochaine_echeance, a.derniere_revision) <= 0)
    {
        strcpy(message, "L'echeance doit etre apres la derniere revision.");
        return 0;
    }
    if (a.heures_vol < 0)
    {
        strcpy(message, "Heures de vol >= 0.");
        return 0;
    }
    return 1;
}

/* ================== Affichage (treeview) ================== */

enum
{
    IMMAT,
    CONSTRUCTEUR,
    MODELE,
    CAPACITE,
    TYPE,
    ETAT,
    AEROPORT,
    ECHEANCE,
    COLUMNS
};

/*******  READ ********/
/* recherche = "" : tous les avions ; sinon seulement ceux qui contiennent ce texte */
void afficher_avions(GtkWidget *liste, char *fichier, char *recherche)
{
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter iter;
    GtkListStore *store;
    FILE *f;
    Avion a;
    char *titres[] = {"Immat.", "Constructeur", "Modele", "Capacite",
                      "Type", "Etat", "Aeroport", "Echeance"};
    char *types[] = {"?", "Regional", "Moyen-courrier", "Long-courrier"};
    char echeance[40];
    int i;

    /* 1. les colonnes : seulement la premiere fois */
    if (gtk_tree_view_get_model(GTK_TREE_VIEW(liste)) == NULL)
    {
        for (i = 0; i < COLUMNS; i++)
        {
            renderer = gtk_cell_renderer_text_new();
            column = gtk_tree_view_column_new_with_attributes(titres[i], renderer, "text", i, NULL);
            gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
        }
    }

    /* 2. le modele : la capacite est un entier, le reste du texte */
    store = gtk_list_store_new(COLUMNS, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);

    /* 3. une ligne du fichier = une ligne du modele */
    f = fopen(fichier, "r");
    if (f != NULL)
    {
        while (lire_avion(f, &a))
        {
            /* strstr(x, y) : NULL si le texte y n'est pas dans x */
            if (strstr(a.immatriculation, recherche) != NULL
                || strstr(a.constructeur, recherche) != NULL
                || strstr(a.modele, recherche) != NULL
                || strstr(a.etat, recherche) != NULL
                || strstr(a.aeroport_attache, recherche) != NULL)
            {
                if (a.type < 1 || a.type > 3) a.type = 0;
                sprintf(echeance, "%02d/%02d/%04d", a.prochaine_echeance.jour,
                        a.prochaine_echeance.mois, a.prochaine_echeance.annee);

                gtk_list_store_append(store, &iter);
                gtk_list_store_set(store, &iter, IMMAT, a.immatriculation,
                                   CONSTRUCTEUR, a.constructeur, MODELE, a.modele,
                                   CAPACITE, a.capacite, TYPE, types[a.type], ETAT, a.etat,
                                   AEROPORT, a.aeroport_attache, ECHEANCE, echeance, -1);
            }
        }
        fclose(f);
    }

    /* 4. donner le modele a la treeview */
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
}


/* ================== Recherche (simple) ================== */
 
/*******  SEARCH par immatriculation ********/
int chercher_avion(char *fichier, char *immat, Avion *a)
{
   // return 0 = not found , retun 1 = found
    FILE *f = fopen(fichier, "r");
    if (f == NULL)
        return 0;
    while (lire_avion(f, a))          /* a est deja un pointeur : pas de & */
    {
        if (strcmp(a->immatriculation, immat) == 0)
        {
            fclose(f);
            return 1;                 /* trouve : *a contient l'avion */
        }
    }
    fclose(f);
    return 0;
}


/* ================== Fonction specifique ================== */
 
/* PlacesDisponibles = CapaciteMax - PlacesReservees */
int places_disponibles(char *fichier, char *immat, int places_reservees)
{
    Avion a;
    if (!chercher_avion(fichier, immat, &a)) // not found 
        return -1;
    if (places_reservees > a.capacite)
        return 0;                     /* complet */
    return a.capacite - places_reservees;
}

/* PlacesReservees d'un vol = ses reservations non annulees */
int places_reservees_vol(char *num_vol)
{
    FILE *f = fopen(FICHIER_RES_AV, "r");
    char ligne[256], vol[20], statut[20];
    int n = 0;
    if (f == NULL)
        return 0;
    while (fgets(ligne, sizeof ligne, f) != NULL)      /* une ligne = une reservation */
        if (sscanf(ligne, "%*s %*s %19s %*d %*d %*d %*s %*s %*d %*d %*d %*s %19s", vol, statut) == 2
            && strcmp(vol, num_vol) == 0 && strcmp(statut, "Annulee") != 0)
            n++;
    fclose(f);
    return n;
}

/* Tableau des places. d.jour = 0 : tous les vols ; sinon ceux de la date d.
   Retourne le nombre de vols affiches. */
int afficher_places_vols(GtkWidget *liste, Date d)
{
    char *titres[] = {"Vol", "Date", "Trajet", "Avion", "Capacite", "Reservees", "Disponibles"};
    char ligne[256], num[10], dep[20], arr[20], immat[10], trajet[50], date[40];
    GtkListStore *store;
    GtkTreeIter iter;
    Date v;
    Avion a;
    FILE *f;
    int i, statut, reservees, n = 0;

    if (gtk_tree_view_get_model(GTK_TREE_VIEW(liste)) == NULL)
        for (i = 0; i < 7; i++)
            gtk_tree_view_append_column(GTK_TREE_VIEW(liste),
                gtk_tree_view_column_new_with_attributes(titres[i],
                    gtk_cell_renderer_text_new(), "text", i, NULL));

    store = gtk_list_store_new(7, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_INT, G_TYPE_INT, G_TYPE_INT);
    f = fopen(FICHIER_VOLS_AV, "r");
    if (f != NULL)
    {
        while (fgets(ligne, sizeof ligne, f) != NULL)  /* une ligne = un vol */
        {
            if (sscanf(ligne, "%9s %19s %19s %d/%d/%d %*s %*s %*s %*s %*d %9s %*d %*d %d",
                       num, dep, arr, &v.jour, &v.mois, &v.annee, immat, &statut) != 8)
                continue;                       /* ligne vide ou incomplete */
            if (statut == 0)
                continue;                       /* vol annule */
            if (d.jour != 0 && comparer_dates(v, d) != 0)
                continue;                       /* pas la bonne date */
            if (!chercher_avion(FICHIER_AVIONS, immat, &a))
                continue;                       /* vol sans avion affecte */
            reservees = places_reservees_vol(num);
            sprintf(trajet, "%s - %s", dep, arr);
            sprintf(date, "%02d/%02d/%04d", v.jour, v.mois, v.annee);
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter, 0, num, 1, date, 2, trajet, 3, immat, 4, a.capacite,
                               5, reservees, 6, places_disponibles(FICHIER_AVIONS, immat, reservees), -1);
            n++;
        }
        fclose(f);
    }
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
    return n;
}

/* 1 si l'avion a deja un vol programme ce jour-la, 0 sinon */
int avion_a_un_vol(char *immat, Date d)
{
    FILE *f = fopen(FICHIER_VOLS_AV, "r");
    char ligne[256], x[10];
    Date v;
    int statut, res = 0;
    if (f == NULL)
        return 0;
    while (fgets(ligne, sizeof ligne, f) != NULL)
        if (sscanf(ligne, "%*s %*s %*s %d/%d/%d %*s %*s %*s %*s %*d %9s %*d %*d %d",
                   &v.jour, &v.mois, &v.annee, x, &statut) == 5
            && statut == 1 && strcmp(x, immat) == 0 && comparer_dates(v, d) == 0)
            res = 1;
    fclose(f);
    return res;
}

/* Copie dans FICHIER_DISPO les avions utilisables a la date d */
void avions_disponibles(char *fichier, Date d)
{
    FILE *f, *g;
    Avion a;

    f = fopen(fichier, "r");
    g = fopen(FICHIER_DISPO, "w");
    if (f != NULL && g != NULL)
    {
        while (lire_avion(f, &a))
        {
            if (strcmp(a.etat, "Operationnel") == 0
                && comparer_dates(d, a.prochaine_echeance) < 0
                && !avion_a_un_vol(a.immatriculation, d))   /* pas deja pris ce jour-la */
                ecrire_avion(g, a);
        }
    }
    if (f != NULL) fclose(f);
    if (g != NULL) fclose(g);
}


/* ================== Chiffres : etat de la flotte ================== */

/* Compte les avions par etat : nb[0] operationnels, nb[1] en maintenance, nb[2] hors service */
void compter_etats(char *fichier, int nb[3])
{
    FILE *f = fopen(fichier, "r");
    Avion a;
    nb[0] = nb[1] = nb[2] = 0;
    if (f == NULL)
        return;
    while (lire_avion(f, &a))
    {
        if (strcmp(a.etat, "Operationnel") == 0)
            nb[0]++;
        else if (strcmp(a.etat, "En_Maintenance") == 0)
            nb[1]++;
        else
            nb[2]++;
    }
    fclose(f);
}

/* Dessine le disque dans le GtkDrawingArea : une part de couleur par etat */
void dessiner_etats(GtkWidget *zone, int nb[3])
{
    double rouge[3] = {0.18, 0.96, 0.75};   /* vert, dore, rouge de la charte */
    double vert[3]  = {0.80, 0.70, 0.22};
    double bleu[3]  = {0.44, 0.00, 0.17};
    double debut = -M_PI / 2, fin;          /* on commence en haut */
    int i, total = nb[0] + nb[1] + nb[2];
    cairo_t *cr = gdk_cairo_create(zone->window);

    for (i = 0; i < 3 && total > 0; i++)
    {
        fin = debut + 2 * M_PI * nb[i] / total;   /* angle proportionnel */
        cairo_set_source_rgb(cr, rouge[i], vert[i], bleu[i]);
        cairo_move_to(cr, 110, 110);              /* centre du disque */
        cairo_arc(cr, 110, 110, 100, debut, fin);
        cairo_fill(cr);
        debut = fin;
    }
    cairo_destroy(cr);
}
