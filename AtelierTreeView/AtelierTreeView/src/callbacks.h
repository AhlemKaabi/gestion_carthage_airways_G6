#include <gtk/gtk.h>


void
on_button1Ajouter_clicked              (GtkWidget       *objet,
                                        gpointer         user_data);

void
on_button2Afficher_clicked             (GtkWidget       *objet,
                                        gpointer         user_data);

void
on_treeview1_row_activated             (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_button4Actualiser_clicked           (GtkWidget       *objet,
                                        gpointer         user_data);

void
on_button3Retours_clicked              (GtkWidget       *objet,
                                        gpointer         user_data);
void vider(GtkWidget *liste);
