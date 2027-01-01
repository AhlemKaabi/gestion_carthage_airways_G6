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
on_AKradioRegional_toggled             (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_AKradioMoyen_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_AKradioLong_toggled                 (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_AKcheckWifi_toggled                 (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_AKcheckDivertissement_toggled       (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_AKcheckBusiness_toggled             (GtkToggleButton *togglebutton,
                                        gpointer         user_data);
                                        
/* ======================= MODULE AVIONS (AK) ======================= */
 
void
on_AKboutonAccAjouterAvion_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
 
void
on_AKboutonModifierAvion_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
 
void
on_AKboutonSupprimerAvion_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
 
void
on_AKboutonSecViderAvion_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
 
void
on_AKboutonRechercherAvion_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
 
void
on_AKbuttonRechercherPN_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
 
void
on_AKbuttonAfficherToutPN_clicked
                                        (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
 
void
on_AKradioRegional_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);
 
void
on_AKradioMoyen_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);
 
void
on_AKradioLong_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);
 
void
on_AKcheckWifi_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);
 
void
on_AKcheckDivertissement_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);
 
void
on_AKcheckBusiness_toggled
                                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);
 
void
on_AKtreeviewAvions_row_activated      (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);                                        
                                        

void
on_AKboutonAvionsDisponibles_clicked   (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_AKboutonRechercherPlaces_clicked    (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
on_AKboutonSecTousVols_clicked         (GtkWidget       *objet_graphique,
                                        gpointer         user_data);

void
actualiser_chiffres (GtkWidget *objet_graphique);

void
on_AKnotebookAvions_switch_page        (GtkWidget       *objet_graphique,
                                        GtkNotebookPage *page,
                                        guint            page_num,
                                        gpointer         user_data);

gboolean
on_AKdrawingareaEtat_expose_event      (GtkWidget       *objet_graphique,
                                        GdkEventExpose  *event,
                                        gpointer         user_data);
