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
on_COMboutonFacebook_clicked (GtkWidget *objet_graphique, gpointer user_data);

void
on_COMboutonInstagram_clicked (GtkWidget *objet_graphique, gpointer user_data);

void
on_COMboutonLinkedin_clicked (GtkWidget *objet_graphique, gpointer user_data);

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
on_AERboutonRecherchePass_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_treeview_aeroports_cursor_changed
                                        (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_SB_button_ajouter_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_button_modifier_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_button_supprimer_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_button_afficher_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_button_affecter_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_button_statistiques_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_button_rechercher_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_button_confirmer_affectation_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_button_annuler_affectation_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_button_calculer_statistiques_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data);

void
on_SB_button_fermer_statistiques_clicked
                                        (GtkButton       *button,
                                        gpointer         user_data);
