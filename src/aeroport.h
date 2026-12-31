#ifndef AEROPORT_H
#define AEROPORT_H

#include <stdio.h>

typedef struct
{
    char code_iata[4];
    char nom[100];
    char ville[60];
    char pays[60];
    int nb_pistes;
    char statut[16];
    int capacite;
} Aeroport;

int aeroport_valide(Aeroport a);

int lire_aeroport(FILE *f, Aeroport *a);

int ajouter_aeroport(const char *fichier, Aeroport a);

int modifier_aeroport(const char *fichier,
                      const char *code, Aeroport a);

int supprimer_aeroport(const char *fichier,
                       const char *code);

int rechercher_aeroport(const char *fichier,
                       const char *code, Aeroport *a);

int rechercher_aeroports(const char *fichier,
                        const char *critere,
                        const char *resultats);


typedef enum
{
    RECHERCHE_TOUS,
    RECHERCHE_IATA,
    RECHERCHE_VILLE
} ModeRechercheAeroport;

int rechercher_aeroports_filtres(
    const char *fichier,
    const char *critere,
    const char *resultats,
    ModeRechercheAeroport mode,
    int ouverts_uniquement);

#endif
