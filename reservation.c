#include "reservation.h"

// 1. Ajouter une réservation (avec vérification d'unicité de l'ID)
int ajouter_reservation(char *filename, Reservation r)
{
    Reservation temp = chercher_reservation(filename, r.id_res);
    if (strcmp(temp.id_res, "-1") != 0)
    {
        return 0; // L'ID existe déjà (unicité non respectée)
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

    // Services supplémentaires (conformes aux labels du fichier Glade)
    if (repas == 1)
        total += 15.0; // Repas particulier (+ 15 DT)

    // Assistance PMR est gratuite (+ 0 DT)
    total += (bagages * 30.0); // Bagages supp. (+ 30 DT par bagage)

    // Application de la remise fidélité (en pourcentage, ex: 10.0 pour 10%)
    if (remise_fidelite > 0)
        total = total * (1.0 - (remise_fidelite / 100.0));

    return total;
}

// 6. Option 1 : Détection de conflits d'horaires (retourne 1 si conflit, 0 sinon)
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
            FILE *fv = fopen(file_vols, "r");
            if (fv != NULL)
            {
                while (fscanf(fv, "%s %s %s %d %d %d %d %d %lf\n",
                              v.num_vol, v.depart, v.destination,
                              &v.date_vol.jour, &v.date_vol.mois, &v.date_vol.annee,
                              &v.heure_dep, &v.heure_arr, &v.prix_base) != EOF)
                {
                    if (strcmp(r.num_vol, v.num_vol) == 0)
                    {
                        // Même date ?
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
double annuler_reservation_passager(char *filename, char *id_res, int heures_avant_depart)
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
