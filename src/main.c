/*  Flashcards application
    Copyright (C) 2019 Paweł Matuszewski

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "gtk/gtk.h"
#include "glib.h"
#include "window.h"
#include "file_management.h"
#include "database.h"
#include "config.h" // TEMP hack

#include "topic_group.h"
#include "group_list.h"

GTree *topic_tree;

void destroy (GtkWidget *widget, gpointer *data) {
    free_subwidget_queue();//TEMP hack
    database_save(topic_tree);
    sqlite3_shutdown();
    g_application_quit (G_APPLICATION (data) );
}

static void activate (GtkApplication* app, gpointer user_data) {
    GtkWidget *window;

    window = gtk_application_window_new (app);
    GtkWidget *main_window = widget_stack_new();
    gtk_container_add (GTK_CONTAINER(window), main_window);
    gtk_widget_show (main_window);

    file_management_setup();
    sqlite3_initialize();
    database_init("database.db");
    topic_tree = database_read();
    init_subwidget_queue();//TEMP hack
    if (topic_tree == NULL) {
        gtk_main_quit();
        return;
    }
    GtkWidget *group_list = group_list_new (topic_tree);
    widget_stack_add_child (main_window, group_list);
    g_signal_connect (main_window, "emptied", G_CALLBACK (destroy), app);

    gtk_window_set_title (GTK_WINDOW (window), "Flashcards");
    gtk_window_set_default_size (GTK_WINDOW (window), 1024, 800);
    gtk_widget_show (window);
}

int main (int    argc, char **argv) {
    GtkApplication *app;
    int status;

    app = gtk_application_new ("pl.edu.uwr.iuniqid.flashcards",
        G_APPLICATION_FLAGS_NONE);
    g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);
    status = g_application_run (G_APPLICATION (app), argc, argv);
    g_object_unref (app);

    return status;
}
