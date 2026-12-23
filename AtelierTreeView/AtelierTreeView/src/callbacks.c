#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>
#include <string.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "personne.h"

void
on_button1Ajouter_clicked              (GtkWidget       *objet,
                                        gpointer         user_data)
{
Personne p;

GtkWidget *input1, *input2,*input3,*input4,*input5;
GtkWidget *fenetre_ajout;

fenetre_ajout=lookup_widget(objet,"windowAjouter");

input1=lookup_widget(objet,"entry1CIN");
input2=lookup_widget(objet,"entry2Nom");
input3=lookup_widget(objet,"entry3Prenom");
input4=lookup_widget(objet,"entry4DteNaissance");
input5=lookup_widget(objet,"entry5Adresse");

strcpy(p.cin,gtk_entry_get_text(GTK_ENTRY(input1)));
strcpy(p.nom,gtk_entry_get_text(GTK_ENTRY(input2)));
strcpy(p.prenom,gtk_entry_get_text(GTK_ENTRY(input3)));
strcpy(p.date_naissance,gtk_entry_get_text(GTK_ENTRY(input4)));
strcpy(p.adresse,gtk_entry_get_text(GTK_ENTRY(input5)));

ajouter_personne(p);
}


void
on_button2Afficher_clicked             (GtkWidget       *objet,
                                        gpointer         user_data)
{
GtkWidget *fenetre_ajout;
GtkWidget *fenetre_afficher;
GtkWidget *treeview1;

fenetre_ajout=lookup_widget(objet,"windowAjouter");


gtk_widget_destroy(fenetre_ajout);
fenetre_afficher=lookup_widget(objet,"windowAffichage");
fenetre_afficher=create_windowAffichage();

gtk_widget_show(fenetre_afficher);


treeview1=lookup_widget(fenetre_afficher,"treeview1");

afficher_personne(treeview1);

}


void
on_treeview1_row_activated             (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{
 GtkTreeIter iter;
        gchar* nom;
        gchar* prenom;
        gchar* date ;
        gchar* adresse;
        gchar* cin;
        Personne p;

        GtkTreeModel *model = gtk_tree_view_get_model(treeview);

        if (gtk_tree_model_get_iter(model, &iter, path)) {
                //obtention des valeurs de la ligne selectionnée

                gtk_tree_model_get (GTK_LIST_STORE(model), &iter, 0, &cin, 1, &nom,2,&prenom,3,&date,4,&adresse, -1);
                // copie des valeurs dans la variable p de type personne pour le passer à la fonction de suppression
                strcpy(p.cin,cin);
                strcpy(p.nom,nom);
                strcpy(p.prenom,prenom);
                strcpy(p.date_naissance,date);
                strcpy(p.adresse,adresse);
                //appel de la fonction de suppression
                supprimmer_personne( p);
                // mise à jour de l'affichage de la treeview
                afficher_personne(treeview);
           }

}


void
on_button4Actualiser_clicked           (GtkWidget       *objet,
                                        gpointer         user_data)
{
GtkWidget *fenetre_afficher,*w1;
GtkWidget *treeview1;


w1=lookup_widget(objet,"windowAffichage");
fenetre_afficher=create_windowAffichage();

gtk_widget_show(fenetre_afficher);

gtk_widget_hide (w1);
treeview1=lookup_widget(fenetre_afficher,"treeview1");

vider(treeview1);
afficher_personne(treeview1);


}


void
on_button3Retours_clicked              (GtkWidget       *objet,
                                        gpointer         user_data)
{

GtkWidget *fenetre_ajout, *fenetre_afficher;

fenetre_afficher=lookup_widget(objet,"windowAffichage");


gtk_widget_destroy(fenetre_afficher);
fenetre_ajout=create_windowAjouter();
gtk_widget_show(fenetre_ajout);


}

