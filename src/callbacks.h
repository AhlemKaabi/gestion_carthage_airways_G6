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
on_MMbtnAjouter_clicked (GtkButton *button, gpointer user_data);

void
on_MMbtnModifier_clicked (GtkButton *button, gpointer user_data);

void
on_MMbtnSupprimer_clicked (GtkButton *button, gpointer user_data);

void
on_MMbtnAffecterAvion_clicked (GtkButton *button, gpointer user_data);

void
on_MMbtnVider_clicked (GtkButton *button, gpointer user_data);

void
on_MMbtnFiltrer_clicked (GtkButton *button, gpointer user_data);

void
on_MMbtnReset_clicked (GtkButton *button, gpointer user_data);

void
on_MMbtnRechercher_clicked (GtkButton *button, gpointer user_data);

void
on_MMbtnRechReset_clicked (GtkButton *button, gpointer user_data);

void
on_MMbtnReserverVol_clicked (GtkButton *button, gpointer user_data);

void
on_MMtreeVols_row_activated (GtkTreeView *treeview, GtkTreePath *path,
                             GtkTreeViewColumn *column, gpointer user_data);

void
on_MMtreeRechVols_cursor_changed (GtkTreeView *treeview, gpointer user_data);


