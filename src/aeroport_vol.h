#ifndef AEROPORT_VOL_H
#define AEROPORT_VOL_H

typedef struct
{
    char id_vol[20];
    char date[11];
    char depart[4];
    char arrivee[4];
} AffectationAeroport;

int affecter_aeroports(const char *id_vol,
                      const char *depart,
                      const char *arrivee);

int aeroport_utilise(const char *code_iata);

int statistiques_aeroport(const char *code_iata,
                          const char *date_debut,
                          const char *date_fin,
                          int *nb_depart,
                          int *nb_arrivee);

#endif
