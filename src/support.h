

#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>


GtkWidget*  lookup_widget              (GtkWidget       *widget,
                                        const gchar     *widget_name);



void        add_pixmap_directory       (const gchar     *directory);



GtkWidget*  create_pixmap              (GtkWidget       *widget,
                                        const gchar     *filename);


GdkPixbuf*  create_pixbuf              (const gchar     *filename);


void        glade_set_atk_action_description (AtkAction       *action,
                                              const gchar     *action_name,
                                              const gchar     *description);

