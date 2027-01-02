#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "passager.h"

static int lire(FILE *f, Passager *p)
{
    return fscanf(f, " %7[^;];%8[^;];%30[^;];%30[^;];%d;%d;%d;%c;%30[^;];%15[^;];%60[^;];%80[^;];%d;%d;%d;%d;%d;%60[^\n]",
        p->id, p->cin, p->nom, p->prenom,
        &p->naissance.jour, &p->naissance.mois, &p->naissance.annee, &p->sexe,
        p->nationalite, p->tel, p->email, p->adresse, &p->newsletter, &p->assistance,
        &p->points, &p->vols, &p->bloque, p->motif) == 18;
}

static void ecrire(FILE *f, Passager p)
{
    fprintf(f, "%s;%s;%s;%s;%d;%d;%d;%c;%s;%s;%s;%s;%d;%d;%d;%d;%d;%s\n",
        p.id, p.cin, p.nom, p.prenom,
        p.naissance.jour, p.naissance.mois, p.naissance.annee, p.sexe,
        p.nationalite, p.tel, p.email, p.adresse, p.newsletter, p.assistance,
        p.points, p.vols, p.bloque, p.motif);
}

int ajouter_passager(const char *filename, Passager p)
{
    FILE *f = fopen(filename, "a");
    if (f == NULL) return 0;
    ecrire(f, p);
    return fclose(f) == 0;
}

/* nouv != NULL : remplace la ligne ; nouv == NULL : supprime la ligne */
static int reecrire(const char *filename, const char *id, const Passager *nouv)
{
    Passager p;
    int tr = 0;
    char temp[300];
    FILE *f, *f2;

    snprintf(temp, sizeof temp, "%s.tmp", filename);
    f = fopen(filename, "r");
    if (f == NULL) return 0;
    f2 = fopen(temp, "w");
    if (f2 == NULL) { fclose(f); return 0; }

    while (lire(f, &p)) {
        if (strcmp(p.id, id) == 0) {
            tr = 1;
            if (nouv != NULL) ecrire(f2, *nouv);
        } else
            ecrire(f2, p);
    }
    if (!feof(f)) tr = 0;        /* ligne illisible : on ne remplace rien */
    fclose(f);
    fclose(f2);

    if (tr && rename(temp, filename) == 0) return 1;
    remove(temp);
    return 0;
}

int modifier_passager(const char *filename, const char *id, Passager nouv)
{
    return reecrire(filename, id, &nouv);
}

int supprimer_passager(const char *filename, const char *id)
{
    return reecrire(filename, id, NULL);
}

Passager chercher_passager(const char *filename, const char *id)
{
    Passager p;
    int tr = 0;
    FILE *f = fopen(filename, "r");
    if (f != NULL) {
        while (!tr && lire(f, &p))
            if (strcmp(p.id, id) == 0) tr = 1;
        fclose(f);
    }
    if (!tr) memset(&p, 0, sizeof p);
    return p;
}

int charger_passagers(const char *filename, Passager t[], int max)
{
    int n = 0;
    FILE *f = fopen(filename, "r");
    if (f == NULL) return 0;
    while (n < max && lire(f, &t[n])) n++;
    fclose(f);
    return n;
}

void generer_id(const char *filename, char id[8])
{
    Passager p;
    int max = 0;
    FILE *f = fopen(filename, "r");
    if (f != NULL) {
        while (lire(f, &p))
            if (atoi(p.id + 1) > max) max = atoi(p.id + 1);
        fclose(f);
    }
    snprintf(id, 8, "P%04d", (max + 1) % 10000);
}

static int chiffres(const char *s, int n)
{
    int i;
    if ((int)strlen(s) != n) return 0;
    for (i = 0; i < n; i++)
        if (!isdigit((unsigned char)s[i])) return 0;
    return 1;
}

static int nom_valide(const char *s)
{
    return strlen(s) >= 2 && strpbrk(s, ";0123456789") == NULL;
}

static int date_valide(Date d)
{
    int jm[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (d.mois < 1 || d.mois > 12 || d.annee < 1900) return 0;
    if ((d.annee % 4 == 0 && d.annee % 100 != 0) || d.annee % 400 == 0) jm[1] = 29;
    return d.jour >= 1 && d.jour <= jm[d.mois - 1] && calculer_age(d) >= 0;
}

const char *verifier_passager(const char *filename, Passager p)
{
    Passager q;
    const char *at;
    int existe = 0;
    FILE *f;

    if (!chiffres(p.cin, 8)) return "CIN invalide : 8 chiffres.";
    f = fopen(filename, "r");
    if (f != NULL) {
        while (!existe && lire(f, &q))
            if (strcmp(q.id, p.id) != 0 && strcmp(q.cin, p.cin) == 0) existe = 1;
        fclose(f);
    }
    if (existe) return "Ce CIN existe deja.";
    if (!nom_valide(p.nom) || !nom_valide(p.prenom)) return "Nom ou prenom invalide.";
    if (!date_valide(p.naissance)) return "Date de naissance invalide.";
    if (p.nationalite[0] == '\0') return "Choisissez une nationalite.";
    if (!chiffres(p.tel, 8)) return "Telephone invalide : 8 chiffres.";
    at = strchr(p.email, '@');
    if (at == NULL || at == p.email || strchr(at, '.') == NULL || strpbrk(p.email, "; "))
        return "Email invalide.";
    if (strlen(p.adresse) < 3 || strchr(p.adresse, ';')) return "Adresse invalide.";
    if (p.bloque && (strcmp(p.motif, "-") == 0 || strchr(p.motif, ';')))
        return "Saisissez le motif du blocage.";
    return NULL;
}

static int comparer(const void *a, const void *b)
{
    const char *x = ((const Passager *)a)->nom, *y = ((const Passager *)b)->nom;
    while (*x && tolower((unsigned char)*x) == tolower((unsigned char)*y)) { x++; y++; }
    return tolower((unsigned char)*x) - tolower((unsigned char)*y);
}

/* Tri fusion O(n log n) */
static void fusion(Passager t[], Passager tmp[], int g, int d, int ordre)
{
    int m, i, j, k;
    if (g >= d) return;
    m = (g + d) / 2;
    fusion(t, tmp, g, m, ordre);
    fusion(t, tmp, m + 1, d, ordre);
    for (i = g, j = m + 1, k = g; k <= d; k++) {
        if (j > d || (i <= m && ordre * comparer(&t[i], &t[j]) <= 0)) tmp[k] = t[i++];
        else tmp[k] = t[j++];
    }
    memcpy(t + g, tmp + g, (d - g + 1) * sizeof(Passager));
}

void trier_par_nom(Passager t[], int n, int ordre)
{
    static Passager tmp[MAX_PASSAGERS];
    fusion(t, tmp, 0, n - 1, ordre);
}

static int contient(const char *s, const char *cle)
{
    size_t i, n = strlen(cle);
    if (n == 0) return 1;
    for (; *s; s++) {
        for (i = 0; i < n && tolower((unsigned char)s[i]) == tolower((unsigned char)cle[i]); i++);
        if (i == n) return 1;
    }
    return 0;
}

int correspond(Passager p, const char *cle)
{
    return contient(p.id, cle) || contient(p.cin, cle) ||
           contient(p.nom, cle) || contient(p.prenom, cle);
}

int calculer_age(Date n)
{
    time_t t = time(NULL);
    struct tm *a = localtime(&t);
    int age = a->tm_year + 1900 - n.annee;
    if (a->tm_mon + 1 < n.mois || (a->tm_mon + 1 == n.mois && a->tm_mday < n.jour)) age--;
    return age;
}

int calculer_points(double montant) { return montant > 0 ? (int)(montant / 10) : 0; }

const char *niveau_fidelite(int points)
{
    if (points >= SEUIL_PLATINUM) return "Platinum";
    if (points >= SEUIL_GOLD)     return "Gold";
    if (points >= SEUIL_SILVER)   return "Silver";
    return "Standard";
}

int remise(int points)
{
    if (points >= SEUIL_PLATINUM) return 15;
    if (points >= SEUIL_GOLD)     return 10;
    if (points >= SEUIL_SILVER)   return 5;
    return 0;
}

/* 1 si la ligne de reservations.txt est a ce passager et n'est pas annulee */
static int lire_reservation(const char *ligne, const char *id, ReservationP *r)
{
    char passager[20], statut[20];
    if (sscanf(ligne, "%*s %19s %9s %d %d %d %*s %*s %*d %*d %*d %lf %19s",
               passager, r->vol, &r->date.jour, &r->date.mois, &r->date.annee,
               &r->prix, statut) != 7)
        return 0;
    r->points = calculer_points(r->prix);
    return strcmp(passager, id) == 0 && strcmp(statut, "Annulee") != 0;
}

/* garde les max dernieres reservations, la plus recente en premier */
int charger_reservations(const char *id, ReservationP t[], int max)
{
    char ligne[256];
    ReservationP r;
    int n = 0;
    FILE *f = fopen(FICHIER_RES_P, "r");
    if (f == NULL) return 0;
    while (fgets(ligne, sizeof ligne, f) != NULL) {
        if (!lire_reservation(ligne, id, &r)) continue;
        if (n < max) n++;
        memmove(t + 1, t, (n - 1) * sizeof(ReservationP));
        t[0] = r;
    }
    fclose(f);
    return n;
}

/* recalcule points et vols du passager ; fichier absent : rien ne change */
int actualiser_fidelite(const char *id)
{
    char ligne[256];
    ReservationP r;
    int points = 0, vols = 0;
    Passager p = chercher_passager(FICHIER_PASSAGERS, id);
    FILE *f;

    if (p.id[0] == '\0') return 0;
    f = fopen(FICHIER_RES_P, "r");
    if (f == NULL) return 0;
    while (fgets(ligne, sizeof ligne, f) != NULL)
        if (lire_reservation(ligne, id, &r)) {
            points += r.points;
            vols++;
        }
    fclose(f);

    if (p.points == points && p.vols == vols) return 1;     /* deja a jour */
    p.points = points;
    p.vols = vols;
    return modifier_passager(FICHIER_PASSAGERS, id, p);
}
