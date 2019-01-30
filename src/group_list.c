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

#include "group_list.h"
#include "group_widget.h"
#include "topic_view.h"
#include  "config.h" // TEMP hack

/**
 * adds @topic TopicGroup to @widget GroupList
 * @id is passed because it is required by g_tree_foreach()
 * which is the primary user of this function
 */
gboolean group_list_add_group(gpointer id, gpointer topic, gpointer widget);
/**
 * removes @tv from @gl Additionally removes TopicGroup
 * stored in @tv from list of groups stored in this widget
 */
void group_delete (TopicView *tv, GroupList *gl);
/**
 * emits "subwidget_opened" and requests widget representing TopicGroup
 * stored in @tv to draw over @gl
 */
void group_open (TopicView *tv, GroupList *gl);
/**
 * callback of "quit" signal from TopicView it created priorly
 */
void group_closed (GroupWidget *gw, GroupList *gl);
/**
 * creates new TopicGroup and TopicView. adds the latter to
 * the list of displayed topic groups
 */
void group_list_create_group (GtkWidget *widget, GroupList *gl);
/**
 * callback of "clicked" signal from exit button
 * requests to be closed by parent widget
 */
void group_list_exit (GtkWidget *widget, GroupList *gl);

enum {
    LIST_EXIT,
    SUBWIDGET_OPENED,
    LAST_SIGNAL
};

static guint group_list_signals[LAST_SIGNAL] = { 0 };

G_DEFINE_TYPE(GroupList, group_list, GTK_TYPE_BOX)

static void group_list_class_init(GroupListClass *klass) {
    GObjectClass *gobject_class;
    GtkWidgetClass *widget_class;

    gobject_class = G_OBJECT_CLASS (klass);
    widget_class = (GtkWidgetClass*) klass;

    group_list_signals[LIST_EXIT] =
        g_signal_new ("quit",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);
    group_list_signals[SUBWIDGET_OPENED] =
        g_signal_new ("subwidget_opened",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);

    gtk_widget_class_set_css_name (widget_class, "group_list");
}

static void group_list_init(GroupList *gl) {
    gtk_orientable_set_orientation (GTK_ORIENTABLE (gl),
                                    GTK_ORIENTATION_VERTICAL);
    gtk_widget_set_hexpand (GTK_WIDGET(gl), TRUE);
    gtk_widget_set_vexpand (GTK_WIDGET(gl), TRUE);
    gl->groups = NULL;
    gl->header_bar = gtk_header_bar_new ();
    gtk_header_bar_set_title (GTK_HEADER_BAR (gl->header_bar), "Flashcards 0.1.29");
    gtk_box_pack_start (GTK_BOX (gl), gl->header_bar, FALSE, FALSE, 0);
    gtk_widget_show (gl->header_bar);
    gl->exit_butt = gtk_button_new_with_label ("X");
    gtk_header_bar_pack_end (GTK_HEADER_BAR (gl->header_bar), gl->exit_butt);
    gtk_widget_show (gl->exit_butt);
    gl->add_butt = gtk_button_new_with_label ("+");
    gtk_header_bar_pack_end (GTK_HEADER_BAR (gl->header_bar), gl->add_butt);
    gtk_widget_show (gl->add_butt);
    gl->scrollbox = gtk_box_new (GTK_ORIENTATION_VERTICAL, 4); 

    GtkWidget *tmp = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy (tmp, GTK_POLICY_NEVER,
        GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_propagate_natural_height(tmp, TRUE);
    gtk_box_pack_start (GTK_BOX (gl), tmp, FALSE, FALSE, 0);
    gtk_widget_set_hexpand (GTK_WIDGET(tmp), TRUE);
    gtk_widget_set_vexpand (GTK_WIDGET(tmp), TRUE);
    gtk_widget_show (tmp);
    gtk_container_add (GTK_CONTAINER(tmp), gl->scrollbox);
    gtk_widget_set_hexpand (GTK_WIDGET(gl->scrollbox), TRUE);
    gtk_widget_set_vexpand (GTK_WIDGET(gl->scrollbox), TRUE);
    gtk_widget_show (gl->scrollbox);

    g_signal_connect (gl->exit_butt, "clicked",
        G_CALLBACK(group_list_exit), gl);
    g_signal_connect (gl->add_butt, "clicked",
        G_CALLBACK(group_list_create_group), gl);
}

GtkWidget* group_list_new (GTree *tree) {
    GtkWidget *widget = g_object_new (TYPE_GROUP_LIST, 0);
    GroupList *gl = GROUP_LIST (widget);

    gl->groups = tree;
    g_tree_foreach (tree, &group_list_add_group, gl);
    
    return widget;
}

gboolean group_list_add_group(gpointer id, gpointer topic, gpointer widget) {
    GroupList *gl = (GroupList*)widget;
    TopicGroup *tg = (TopicGroup*)topic;

    GtkWidget *tw = topic_view_new(tg);
    gtk_widget_show(tw);
    gtk_box_pack_start(GTK_BOX(gl->scrollbox), tw, FALSE, FALSE, 0);

    g_signal_connect (tw, "clicked", G_CALLBACK(group_open), gl);
    g_signal_connect (tw, "delete", G_CALLBACK(group_delete), gl);

    return FALSE;
}

void group_delete (TopicView *tv, GroupList *gl) {
    g_tree_remove(gl->groups, &(tv->group->id));
    gtk_widget_destroy (GTK_WIDGET (tv));
}

void group_closed (GroupWidget *gw, GroupList *gl) {
    //gtk_widget_show (gl->scrollbox);
    //gtk_widget_show (gl->header_bar);
    //gtk_widget_destroy(gw);
}

void group_open (TopicView *tv, GroupList *gl) {
    //gtk_widget_hide (gl->scrollbox);
    //gtk_widget_hide (gl->header_bar);
    GroupWidget *gw = group_widget_new(tv->group);
    add_new_focused_child_to_queue(gw); // TEMP hack
    g_signal_emit (gl, group_list_signals[SUBWIDGET_OPENED], 0);
    //gtk_box_pack_start(GTK_BOX(gl), gw, TRUE, TRUE, 0);
    //gtk_widget_show(gw);
    g_signal_connect(gw, "quit", G_CALLBACK(group_closed), gl);
}

void group_list_create_group (GtkWidget *widget, GroupList *gl) {
    TopicGroup *tg = topic_group_new();
    topic_group_set_name(tg, "Unnamed Group");
    if (tg == NULL) return;
    g_tree_insert (gl->groups, &(tg->id), tg);
    group_list_add_group(NULL, tg, gl);
}

void group_list_exit (GtkWidget *widget, GroupList *gl) {
    g_signal_emit (gl, group_list_signals[LIST_EXIT], 0);
}
