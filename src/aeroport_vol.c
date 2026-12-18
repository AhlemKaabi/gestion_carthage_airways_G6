#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "aeroport.h"
#include "aeroport_vol.h"

#define AEROPORTS "../data/aeroports.txt"
#define VOLS "../data/vols_aeroports_demo.txt"
#define AFFECTATIONS "../data/affectations_aeroports.txt"
#define TEMPORAIRE "../data/affectations_aeroports.tmp"

/* Rechercher un vol et recuperer sa date */
static int trouver_vol(const char *id_vol, char *date)
{
    FILE *f;
    char ligne[128];
    char id[20], d[11];

    f = fopen(VOLS, "r");

    if (f == NULL)
        return -1;

    while (fgets(ligne, sizeof(ligne), f))
    {
        if (sscanf(ligne, "%19[^|]|%10[^\r\n]", id, d) == 2)
        {
            if (strcmp(id, id_vol) == 0)
            {
                strcpy(date, d);
                fclose(f);
                return 1;
            }
        }
    }

    int erreur = ferror(f);
    fclose(f);
    return erreur ? -1 : 0;
}

/* Lire une affectation */
static int lire_affectation(FILE *f, AffectationAeroport *a)
{
    char ligne[128];

    if (fgets(ligne, sizeof(ligne), f) == NULL)
        return ferror(f) ? -1 : 0;

    ligne[strcspn(ligne, "\r\n")] = '\0';

    int n = 0;
    if (sscanf(ligne, "%19[^|]|%10[^|]|%3[^|]|%3[^|]%n",
               a->id_vol, a->date,
               a->depart, a->arrivee, &n) != 4)
        return -1;

    return ligne[n] == '\0' ? 1 : -1;
}

/* Affecter deux aeroports a un vol */
int affecter_aeroports(const char *id_vol,
                      const char *depart,
                      const char *arrivee)
{
    Aeroport ad, aa;
    AffectationAeroport ancienne;
    FILE *f, *tmp;
    char date[11];
    int r, ok = 1;

    if (id_vol == NULL || depart == NULL || arrivee == NULL)
        return -6;

    if (strcmp(depart, arrivee) == 0)
        return -4;

    r = trouver_vol(id_vol, date);

    if (r < 0)
        return -1;

    if (r == 0)
        return -2;

    if (rechercher_aeroport(AEROPORTS, depart, &ad) != 1 ||
        rechercher_aeroport(AEROPORTS, arrivee, &aa) != 1)
        return -3;

    if (strcmp(ad.statut, "Ouvert") != 0 ||
        strcmp(aa.statut, "Ouvert") != 0)
        return -5;

    f = fopen(AFFECTATIONS, "r");

    if (f == NULL && errno != ENOENT)
        return -1;

    tmp = fopen(TEMPORAIRE, "w");

    if (tmp == NULL)
    {
        if (f != NULL)
            fclose(f);
        return -1;
    }

    if (f != NULL)
    {
        while ((r = lire_affectation(f, &ancienne)) == 1)
        {
            if (strcmp(ancienne.id_vol, id_vol) != 0)
            {
                if (fprintf(tmp, "%s|%s|%s|%s\n",
                            ancienne.id_vol,
                            ancienne.date,
                            ancienne.depart,
                            ancienne.arrivee) < 0)
                    ok = 0;
            }
        }

        if (r < 0)
            ok = 0;

        fclose(f);
    }

    if (fprintf(tmp, "%s|%s|%s|%s\n",
                id_vol, date, depart, arrivee) < 0)
        ok = 0;

    if (fclose(tmp) != 0)
        ok = 0;

    if (!ok || rename(TEMPORAIRE, AFFECTATIONS) != 0)
    {
        remove(TEMPORAIRE);
        return -1;
    }

    return 1;
}

/* Verifier si un aeroport est utilise par un vol */
int aeroport_utilise(const char *code_iata)
{
    FILE *f;
    AffectationAeroport a;
    int r;

    f = fopen(AFFECTATIONS, "r");

    if (f == NULL)
        return errno == ENOENT ? 0 : -1;

    while ((r = lire_affectation(f, &a)) == 1)
    {
        if (strcmp(a.depart, code_iata) == 0 ||
            strcmp(a.arrivee, code_iata) == 0)
        {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return r < 0 ? -1 : 0;
}

/* Calculer les statistiques par aeroport et periode */
int statistiques_aeroport(const char *code_iata,
                          const char *date_debut,
                          const char *date_fin,
                          int *nb_depart,
                          int *nb_arrivee)
{
    FILE *f;
    AffectationAeroport a;
    int r;

    *nb_depart = 0;
    *nb_arrivee = 0;

    if (strcmp(date_debut, date_fin) > 0)
        return -2;

    f = fopen(AFFECTATIONS, "r");

    if (f == NULL)
        return errno == ENOENT ? 1 : -1;

    while ((r = lire_affectation(f, &a)) == 1)
    {
        if (strcmp(a.date, date_debut) >= 0 &&
            strcmp(a.date, date_fin) <= 0)
        {
            if (strcmp(a.depart, code_iata) == 0)
                (*nb_depart)++;

            if (strcmp(a.arrivee, code_iata) == 0)
                (*nb_arrivee)++;
        }
    }

    fclose(f);

    return r < 0 ? -1 : 1;
}
