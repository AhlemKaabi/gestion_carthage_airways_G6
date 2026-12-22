#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "greetings.h"


void
on_buttonInputAffiche_clicked (GtkWidget *graphic_object, gpointer user_data)
{

	GtkWidget * input, *output;
	char read_nom[50], write_nom[50];
	
	input = lookup_widget(graphic_object, "AKentryInput");
	output = lookup_widget(graphic_object, "AKlableOutput");
	
	strcpy(read_nom, gtk_entry_get_text(GTK_ENTRY(input)));

    sayHello(read_nom, write_nom);
    // Modifiez le texte de labelHello
    
    gtk_label_set_text(GTK_LABEL(output), write_nom);
}

