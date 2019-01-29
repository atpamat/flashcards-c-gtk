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
#include "flashcard_edit.h"
#include "quiz.h"
#include "topic_group.h"
#include "group_widget.h"
#include "database.h"

//@TEMP
static void print_hello (GroupWidget *flashcard_group, GtkWidget *window) {
    database_save(topic_tree);
    gtk_widget_hide(flashcard_group);
    sqlite3_shutdown();
}
void main_test(GtkWidget *window) {
sqlite3_initialize();
    g_print("%s\n", sqlite3_libversion());
    database_init("database.db");
    topic_tree = database_read();
    if (topic_tree == NULL) return;
    g_print ("read\n");
    gtk_widget_set_hexpand (GTK_WIDGET(window), TRUE);
    gtk_widget_set_vexpand (GTK_WIDGET(window), TRUE);
    /*
    tg = topic_group_new();
    flash = flashcard_new();
    flashcard_set_sides(flash, "test", "reverse\ntest");
    flashcard_set_rimage(flash, "rtest.jpg");
    topic_group_add_flashcard(tg, flash);
    flash = flashcard_new();
    flashcard_set_sides(flash, "test2", "reverse second\ntest");
    flashcard_set_image(flash, "rtest.jpg");
    flashcard_set_score(flash, 20);
    topic_group_add_flashcard(tg, flash);
    */
    guint id = 1;
    tg = g_tree_lookup (topic_tree, &id);
    if (tg == NULL) {tg = topic_group_new();
        g_tree_insert (topic_tree, &(tg->id), tg);
    }

    flashcard_group = group_widget_new(tg);
    gtk_widget_set_hexpand (GTK_WIDGET(window), TRUE);
    gtk_container_add (GTK_CONTAINER (window), flashcard_group);
    g_signal_connect (flashcard_group, "group_closed",
        G_CALLBACK (print_hello), window);
    gtk_widget_show (flashcard_group);
    
    /*
    quiz = quiz_new (tg, 5);
    gtk_container_add (GTK_CONTAINER (window), quiz);
    g_signal_connect (quiz, "quiz_finished",
        G_CALLBACK (print_hello), NULL);
    //gtk_widget_show (quiz);

  button_box = gtk_button_box_new (GTK_ORIENTATION_HORIZONTAL);
  gtk_container_add (GTK_CONTAINER (window), button_box);
  button = gtk_button_new_with_label ("Hello World");
  g_signal_connect (button, "clicked", G_CALLBACK (print_hello), NULL);
  g_signal_connect_swapped (button, "clicked", G_CALLBACK (gtk_widget_destroy),
    window);
  gtk_container_add (GTK_CONTAINER (button_box), button);
  */
}

GtkWidget* main_window_new() {
    main_window = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);

    //@TEMP
    main_test(main_window);

    return main_window;
}
