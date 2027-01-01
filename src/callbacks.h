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
