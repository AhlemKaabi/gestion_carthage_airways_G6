#include "aeroport.h"
#include <string.h>
#include <ctype.h>
#include <errno.h>

/* Verification d'un champ texte */
static int texte_valide(const char *s)
{
    if (strpbrk(s, "|\n\r") != NULL)
        return 0;

    while (*s)
    {
        if (!isspace((unsigned char)*s))
            return 1;
        s++;
    }
    return 0;
}

/* Controle de saisie */
int aeroport_valide(Aeroport a)
{
    int i;

    if (strlen(a.code_iata) != 3)
        return 0;

    for (i = 0; i < 3; i++)
        if (a.code_iata[i] < 'A' || a.code_iata[i] > 'Z')
            return 0;

    if (!texte_valide(a.nom) ||
        !texte_valide(a.ville) ||
        !texte_valide(a.pays))
        return 0;

    if (a.nb_pistes < 1 || a.nb_pistes > 100 ||
        a.capacite < 1 || a.capacite > 100000)
        return 0;

    if (strcmp(a.statut, "Ouvert") != 0 &&
        strcmp(a.statut, "Fermé") != 0)
        return 0;

    return 1;
}

/* Lecture du prochain aeroport correct du fichier.
   Une ligne vide ou incorrecte est ignoree : on passe a la suivante.
   Retourne 1 si un aeroport est lu, 0 a la fin du fichier, -1 si erreur. */
int lire_aeroport(FILE *f, Aeroport *a)
{
    char ligne[512];
    int fin;

    while (fgets(ligne, sizeof(ligne), f) != NULL)
    {
        ligne[strcspn(ligne, "\r\n")] = '\0';
        fin = 0;

        if (sscanf(ligne,
            "%3[^|]|%99[^|]|%59[^|]|%59[^|]|%d|%15[^|]|%d%n",
            a->code_iata, a->nom, a->ville, a->pays,
            &a->nb_pistes, a->statut, &a->capacite, &fin) == 7
            && ligne[fin] == '\0' && aeroport_valide(*a))
            return 1;
    }

    return ferror(f) ? -1 : 0;
}

/* Ecriture d'un aeroport dans un fichier */
static int ecrire_aeroport(FILE *f, Aeroport a)
{
    return fprintf(f, "%s|%s|%s|%s|%d|%s|%d\n",
        a.code_iata, a.nom, a.ville, a.pays,
        a.nb_pistes, a.statut, a.capacite) >= 0;
}

/* Recherche par code IATA */
int rechercher_aeroport(const char *fichier,
                       const char *code, Aeroport *a)
{
    FILE *f = fopen(fichier, "r");
    int r;

    if (f == NULL)
        return errno == ENOENT ? 0 : -1;

    while ((r = lire_aeroport(f, a)) == 1)
    {
        if (strcmp(a->code_iata, code) == 0)
        {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return r < 0 ? -1 : 0;
}

/* Ajout avec verification d'unicite */
int ajouter_aeroport(const char *fichier, Aeroport a)
{
    FILE *f;
    Aeroport existant;
    int r, ok;

    if (!aeroport_valide(a))
        return -2;

    r = rechercher_aeroport(fichier, a.code_iata, &existant);

    if (r == 1)
        return -3;

    if (r < 0)
        return -1;

    f = fopen(fichier, "a");
    if (f == NULL)
        return -1;

    ok = ecrire_aeroport(f, a);

    if (fclose(f) != 0)
        ok = 0;

    return ok ? 1 : -1;
}

/* Reecriture pour modification ou suppression */
static int reecrire(const char *fichier,
                   const char *code, const Aeroport *nouveau)
{
    FILE *f, *tmp;
    Aeroport a;
    char temporaire[512];
    int r, trouve = 0, ok = 1;

    if (snprintf(temporaire, sizeof(temporaire),
                 "%s.tmp", fichier) >= (int)sizeof(temporaire))
        return -1;

    f = fopen(fichier, "r");
    if (f == NULL)
        return errno == ENOENT ? 0 : -1;

    tmp = fopen(temporaire, "w");
    if (tmp == NULL)
    {
        fclose(f);
        return -1;
    }

    while ((r = lire_aeroport(f, &a)) == 1)
    {
        if (strcmp(a.code_iata, code) == 0)
        {
            trouve++;

            if (nouveau != NULL &&
                !ecrire_aeroport(tmp, *nouveau))
                ok = 0;
        }
        else if (!ecrire_aeroport(tmp, a))
            ok = 0;
    }

    if (r < 0)
        ok = 0;

    fclose(f);

    if (fclose(tmp) != 0)
        ok = 0;

    if (!ok || trouve != 1)
    {
        remove(temporaire);
        return !ok || trouve > 1 ? -1 : 0;
    }

    if (rename(temporaire, fichier) != 0)
    {
        remove(temporaire);
        return -1;
    }

    return 1;
}

/* Modification */
int modifier_aeroport(const char *fichier,
                      const char *code, Aeroport a)
{
    if (!aeroport_valide(a))
        return -2;

    if (strcmp(code, a.code_iata) != 0)
        return -2;

    return reecrire(fichier, code, &a);
}

/* Suppression */
int supprimer_aeroport(const char *fichier,
                       const char *code)
{
    return reecrire(fichier, code, NULL);
}

/* Recherche sans distinction majuscule/minuscule ASCII */
static int contient(const char *texte, const char *critere)
{
    const char *a, *b;

    if (*critere == '\0')
        return 1;

    while (*texte)
    {
        a = texte;
        b = critere;

        while (*a && *b &&
               tolower((unsigned char)*a) ==
               tolower((unsigned char)*b))
        {
            a++;
            b++;
        }

        if (*b == '\0')
            return 1;

        texte++;
    }

    return 0;
}

/* Recherche multicritere avec fichier de resultats */
int rechercher_aeroports_filtres(
    const char *fichier,
    const char *critere,
    const char *resultats,
    ModeRechercheAeroport mode,
    int ouverts_uniquement)
{
    FILE *f, *res;
    Aeroport a;
    int compteur = 0, r = 0, ok = 1;

    if (strcmp(fichier, resultats) == 0)
        return -1;

    f = fopen(fichier, "r");

    if (f == NULL && errno != ENOENT)
        return -1;

    res = fopen(resultats, "w");

    if (res == NULL)
    {
        if (f != NULL)
            fclose(f);
        return -1;
    }

    if (f != NULL)
    {
        while ((r = lire_aeroport(f, &a)) == 1)
        {
            if ((!ouverts_uniquement ||
                 strcmp(a.statut, "Ouvert") == 0) &&
                (critere[0] == '\0' ||
                 (mode == RECHERCHE_IATA &&
                  contient(a.code_iata, critere)) ||
                 (mode == RECHERCHE_VILLE &&
                  contient(a.ville, critere)) ||
                 (mode == RECHERCHE_TOUS &&
                  (contient(a.code_iata, critere) ||
                   contient(a.nom, critere) ||
                   contient(a.ville, critere) ||
                   contient(a.pays, critere) ||
                   contient(a.statut, critere)))))
            {
                if (!ecrire_aeroport(res, a))
                    ok = 0;
                else
                    compteur++;
            }
        }

        fclose(f);
    }

    if (fclose(res) != 0)
        ok = 0;

    return r < 0 || !ok ? -1 : compteur;
}


int rechercher_aeroports(const char *fichier,
                        const char *critere,
                        const char *resultats)
{
    return rechercher_aeroports_filtres(
        fichier, critere, resultats,
        RECHERCHE_TOUS, 0);
}
