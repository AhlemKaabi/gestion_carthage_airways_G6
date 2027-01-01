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
on_CKBtnPNProfilCharger_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnPNProfilMaj_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnPNRechercherVol_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnPNTousVols_clicked             (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnAutoaffecter_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnActualiserplanning_clicked     (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnPNAjdminAjouter_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnPNAdminModifier_clicked        (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnPNAdminSupprimer_clicked       (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnPNAdminReset_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnPNAdminRechercher_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnPNAdminToutAfficher_clicked    (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnStatActualiser_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnLicFiltrer_clicked             (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnLicActualiser_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKBtnLicEnregistrer_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_CKTreeViewPNAdmin_row_activated     (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);
