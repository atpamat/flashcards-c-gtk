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

#include "topic_view.h"

/**
 * emits "delete" signal
 */
void topic_view_delete_request (GtkWidget *widget, TopicView *data);
/**
 * emits "clicked" signal
 */
void topic_view_open_request (GtkWidget *widget, TopicView *data);
/**
 * updates @tv with data from @tv->topic_group
 */
void topic_view_update (TopicView *tv);

enum {
    TOPIC_VIEW_OPEN,
    TOPIC_VIEW_EDITED,
    TOPIC_VIEW_DELETE,
    LAST_SIGNAL
};

static guint topic_view_signals[LAST_SIGNAL] = { 0 };

G_DEFINE_TYPE(TopicView, topic_view, GTK_TYPE_BOX)

static void topic_view_class_init(TopicViewClass *klass) {
    GObjectClass *gobject_class;
    GtkWidgetClass *widget_class;

    gobject_class = G_OBJECT_CLASS (klass);
    widget_class = (GtkWidgetClass*) klass;

    topic_view_signals[TOPIC_VIEW_OPEN] =
        g_signal_new ("clicked",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);

    topic_view_signals[TOPIC_VIEW_EDITED] =
        g_signal_new ("edited",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);

    topic_view_signals[TOPIC_VIEW_DELETE] =
        g_signal_new ("delete",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);

    gtk_widget_class_set_css_name (widget_class, "topic_view");
}

static void topic_view_init(TopicView *tv) {
    tv->details = gtk_label_new ("Unnamed Group");
    tv->del_button = gtk_button_new_with_label ("Delete");
    tv->open_button = gtk_button_new_with_label ("Open");

    gtk_box_pack_start(GTK_BOX (tv), tv->details, FALSE, FALSE, 0);
    gtk_widget_show (tv->details);
    gtk_box_pack_end(GTK_BOX (tv), tv->del_button, FALSE, FALSE, 0);
    gtk_widget_show (tv->del_button);
    gtk_box_pack_end(GTK_BOX (tv), tv->open_button, FALSE, FALSE, 0);
    gtk_widget_show (tv->open_button);

    g_signal_connect (tv->del_button, "clicked",
        G_CALLBACK(topic_view_delete_request), tv);
    g_signal_connect (tv->open_button, "clicked",
        G_CALLBACK(topic_view_open_request), tv);
}

GtkWidget* topic_view_new(TopicGroup *tg) {
    GtkWidget *widget = g_object_new (TYPE_TOPIC_VIEW, 0);
    TopicView *tv = TOPIC_VIEW (widget);

    tv->group = tg;
    topic_view_update(tv);
    return widget;
}

void topic_view_update (TopicView *tv) {
    TopicGroup *t = tv->group;
    if (t->name == NULL) return;
    gchar* name = t->name->str;
    gtk_label_set_text (GTK_LABEL (tv->details), name);
}

void topic_view_delete_request (GtkWidget *widget, TopicView *data) {
    g_signal_emit (data, topic_view_signals[TOPIC_VIEW_DELETE], 0);
}

void topic_view_open_request (GtkWidget *widget, TopicView *data) {
    g_signal_emit (data, topic_view_signals[TOPIC_VIEW_OPEN], 0);
}
