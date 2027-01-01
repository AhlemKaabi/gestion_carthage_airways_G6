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
on_WGtreeviewVols_row_activated        (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_WGtreeviewVols_cursor_changed       (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_WGboutonModifier_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_WGgtreeview_cursor_changed          (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_WGgtreeview_row_activated           (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_WGgboutonStats_clicked              (GtkButton       *button,
                                        gpointer         user_data);

void
on_WGgboutonCalculer_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_WGgboutonChercher_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_WGgboutonModifier_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_WGgboutonAjouter_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_WGgcheckBloque_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_WGgboutonSupprimer_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_WGgboutonVider_clicked              (GtkButton       *button,
                                        gpointer         user_data);

void
on_WGgboutonTriZA_clicked              (GtkButton       *button,
                                        gpointer         user_data);

void
on_WGgboutonTriAZ_clicked              (GtkButton       *button,
                                        gpointer         user_data);

void
on_WGgboutonReinit_clicked             (GtkButton       *button,
                                        gpointer         user_data);
