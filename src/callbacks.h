#include <gtk/gtk.h>


void
on_COMwindowPrincipale_destroy         (GtkObject       *object,
                                        gpointer         user_data);

void
on_COMboutonAccConnexion_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonSecQuitter_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonAccValiderConnexion_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonSecRetour_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonAdminPassagers_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonAdminVols_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonAdminReservations_clicked  (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonAdminPersonnel_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonAdminAvions_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonAdminAeroports_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonSecDeconnexion_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_COMboutonSecRetourAdmin_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_ALtreeviewVolsDispo_row_activated   (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_ALtreeviewMesRes_row_activated      (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_ALtreeviewAdminRes_row_activated    (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_ALradioEconomique_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ALradioAffaires_toggled             (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ALradioPremiere_toggled             (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ALcheckRepasReserver_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ALcheckPmrReserver_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ALcheckBagageReserver_toggled       (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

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
