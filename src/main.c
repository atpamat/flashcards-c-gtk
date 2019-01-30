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
#include "window.h"
#include "file_management.h"

void destroy (GtkWidget *widget, gpointer *data)
{
    // save all data here probably
    gtk_main_quit ();
}

static void activate (GtkApplication* app, gpointer user_data) {
    file_management_setup();
    GtkWidget *window;

    window = gtk_application_window_new (app);
    GtkWidget *main_window = main_window_new();
    gtk_container_add (GTK_CONTAINER(window), main_window);
    gtk_widget_show (main_window);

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
