#include <gtk/gtk.h>


/* ==================== MODULE RESERVATIONS (AL) ==================== */

void ouvrir_reservations(GtkWidget *objet);

void
on_ALboutonFiltrerVolsDispo_clicked    (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonCalculerPrix_clicked        (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonConfirmerReservation_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonModifierSiege_clicked       (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonAnnulerRes_clicked          (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonActualiserMesRes_clicked    (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonAjouterRes_clicked          (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonModifierRes_clicked         (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonSupprimerRes_clicked        (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonViderRes_clicked            (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonRechercherRes_clicked       (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_ALboutonAfficherToutRes_clicked     (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
