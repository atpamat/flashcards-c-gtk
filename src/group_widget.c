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

#include "group_widget.h"
#include "flashcard.h"
#include "flashcard_edit.h"

void group_widget_add_flashcard (Flashcard *f, gpointer gwp);
void group_widget_delete_flashcard (FlashcardEdit *fe, GroupWidget *gw);
void group_widget_flashcard_edited( FlashcardEdit *fe, GroupWidget *gw);

enum {
    WIDGET_EXIT,
    LAST_SIGNAL
};

static guint group_widget_signals[LAST_SIGNAL] = { 0 };

G_DEFINE_TYPE(GroupWidget, group_widget, GTK_TYPE_BOX)

static void group_widget_class_init(GroupWidgetClass *klass) {
    GObjectClass *gobject_class;
    GtkWidgetClass *widget_class;

    gobject_class = G_OBJECT_CLASS (klass);
    widget_class = (GtkWidgetClass*) klass;

    gtk_widget_class_set_css_name (widget_class, "group_widget");
}

static void group_widget_init(GroupWidget *gw) {
    gtk_orientable_set_orientation (GTK_ORIENTABLE (gw),
                                    GTK_ORIENTATION_VERTICAL);
    gw->topic_group = NULL;
    gw->header_bar = gtk_header_bar_new ();
    gtk_box_pack_start (GTK_BOX (gw), gw->header_bar, FALSE, FALSE, 0);
    gtk_widget_show (gw->header_bar);
    gtk_header_bar_set_title (GTK_HEADER_BAR (gw->header_bar), "Unnamed Group");
    gw->scrollbox = gtk_box_new (GTK_ORIENTATION_VERTICAL, 4); 

    GtkWidget *tmp = gtk_scrolled_window_new(NULL, NULL);
    gtk_box_pack_start (GTK_BOX (gw), tmp, FALSE, FALSE, 0);
    gtk_widget_show (tmp);
    gtk_container_add (GTK_CONTAINER(tmp), gw->scrollbox);
    gtk_widget_show (gw->scrollbox);
}

GtkWidget* group_widget_new (TopicGroup *tg) {
    GtkWidget *widget = g_object_new (TYPE_GROUP_WIDGET, 0);
    GroupWidget *gw = GROUP_WIDGET (widget);

    group_widget_set (gw, tg);
    
    return widget;
}

void group_widget_set (GroupWidget *gw, TopicGroup *tg) {
    gw->topic_group = tg;
    for_flashcard_in_topic_group(tg, &group_widget_add_flashcard, gw);
}

void group_widget_add_flashcard (Flashcard *f, gpointer gwp) {
    GtkWidget *widget = flashcard_edit_new (f);
    GroupWidget *gw = (GroupWidget*) gwp;
    // connect signals
    g_signal_connect (widget, "flashcard_delete",
        G_CALLBACK(group_widget_delete_flashcard), gw);
    g_signal_connect (widget, "flashcard_edited",
        G_CALLBACK(group_widget_flashcard_edited), gw);
    g_print ("TEST2\n");
    if (widget == NULL) {
        g_print ("NULL\n");
    }
    gtk_box_pack_start (GTK_BOX (gw->scrollbox), widget, FALSE, FALSE, 0);
    gtk_widget_show (widget);
}

void group_widget_delete_flashcard (FlashcardEdit *fe, GroupWidget *gw) {
    gtk_widget_destroy (GTK_WIDGET (fe));
}

void group_widget_flashcard_edited( FlashcardEdit *fe, GroupWidget *gw) {

}
