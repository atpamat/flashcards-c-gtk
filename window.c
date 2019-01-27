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

#include "window.h"
#include "flashcard_widget.h"
#include "quiz.h"

//@TEMP
static void print_hello (GtkWidget *widget, gpointer data) {
  g_print ("Hello World\n");
}
void main_test(GtkWidget *window) {
    flash.obverse = g_string_new ("test");
    flash.reverse = g_string_new ("reverse\ntest");
    flash.image = g_string_new("test.jpg");
    flash.rimage = g_string_new("rtest.jpg");
    flash.image_flags = HAS_REVERSE_IMAGE;
    
    flashcard_widget = flashcard_widget_new (&flash);
    quiz = quiz_new (NULL);
    gtk_container_add (GTK_CONTAINER (window), quiz);
    g_signal_connect (quiz, "quiz_finished",
        G_CALLBACK (print_hello), NULL);
    gtk_widget_show (flashcard_widget);

  button_box = gtk_button_box_new (GTK_ORIENTATION_HORIZONTAL);
  gtk_container_add (GTK_CONTAINER (window), button_box);
  button = gtk_button_new_with_label ("Hello World");
  g_signal_connect (button, "clicked", G_CALLBACK (print_hello), NULL);
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (gtk_widget_destroy),
    window);
  gtk_container_add (GTK_CONTAINER (button_box), button);
}

GtkWidget* main_window_new() {
    main_window = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);

    //@TEMP
    main_test(main_window);

    return main_window;
}
