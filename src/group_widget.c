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
#include "quiz.h"
#include "config.h" // TEMP hack
#include "external_data.h"

/**
 * creates a widget representing Flashcard @f and adds it to @gw
 */
void group_widget_add_flashcard (Flashcard *f, gpointer gwp);
/**
 * removes @fe from @gw and removes Flashcard representing it
 * from TopicGroup corresponding to @gw
 */
void group_widget_delete_flashcard (FlashcardEdit *fe, GroupWidget *gw);
/**
 * callback of "flashcard_edited" signal from FlashcardEdit widgets
 * does nothing
 */
void group_widget_flashcard_edited( FlashcardEdit *fe, GroupWidget *gw);
/**
 * creates new Flashcard and calls group_widget_add_flashcard() for it
 */
void group_widget_create_flashcard (GtkWidget *widget, GroupWidget *gw);
/**
 * Creates Quiz widget and draws it over itself by emitting "subwidget_opened"
 * signal.
 */
void group_widget_take_quiz (GtkWidget *widget, GroupWidget *gw);
/**
 * callback of "clicked" signal from import button
 * creates GtkFileChooser widget to select file
 */ 
void group_widget_import_data (GtkWidget *widget, GroupWidget *gw);
/**
 * callback from closing GtkFileChooser dialog
 * imports data from file if file was chosen in @dia
 */
void group_widget_import_data_response (GtkDialog *dia, gint res, gpointer data);
/**
 * emits "quit" signal as a request to be removed from view
 */
void group_widget_exit (GtkWidget *widget, GroupWidget *gw);

enum {
    WIDGET_EXIT,
    SUBWIDGET_OPENED,
    LAST_SIGNAL
};

static guint group_widget_signals[LAST_SIGNAL] = { 0 };

G_DEFINE_TYPE(GroupWidget, group_widget, GTK_TYPE_BOX)

static void group_widget_class_init(GroupWidgetClass *klass) {
    GObjectClass *gobject_class;
    GtkWidgetClass *widget_class;

    gobject_class = G_OBJECT_CLASS (klass);
    widget_class = (GtkWidgetClass*) klass;

    group_widget_signals[WIDGET_EXIT] =
        g_signal_new ("quit",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);
    group_widget_signals[SUBWIDGET_OPENED] =
        g_signal_new ("subwidget_opened",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);

    gtk_widget_class_set_css_name (widget_class, "group_widget");
}

static void group_widget_init(GroupWidget *gw) {
    gtk_orientable_set_orientation (GTK_ORIENTABLE (gw),
                                    GTK_ORIENTATION_VERTICAL);
    gtk_widget_set_hexpand (GTK_WIDGET(gw), TRUE);
    gtk_widget_set_vexpand (GTK_WIDGET(gw), TRUE);
    gw->topic_group = NULL;
    gw->header_bar = gtk_header_bar_new ();
    gtk_box_pack_start (GTK_BOX (gw), gw->header_bar, FALSE, FALSE, 0);
    gtk_widget_show (gw->header_bar);
    gw->exit_butt = gtk_button_new_with_label ("X");
    gtk_header_bar_pack_end (GTK_HEADER_BAR (gw->header_bar), gw->exit_butt);
    gtk_widget_show (gw->exit_butt);
    gw->add_butt = gtk_button_new_with_label ("+");
    gtk_header_bar_pack_end (GTK_HEADER_BAR (gw->header_bar), gw->add_butt);
    gtk_widget_show (gw->add_butt);
    gtk_header_bar_set_title (GTK_HEADER_BAR (gw->header_bar), "Unnamed Group");
    gw->quiz_butt = gtk_button_new_with_label ("Take Quiz");
    gtk_header_bar_pack_end (GTK_HEADER_BAR (gw->header_bar), gw->quiz_butt);
    gtk_widget_show (gw->quiz_butt);
    gw->ext_butt = gtk_button_new_with_label ("Import");
    gtk_header_bar_pack_end (GTK_HEADER_BAR (gw->header_bar), gw->ext_butt);
    gtk_widget_show (gw->ext_butt);
    gw->scrollbox = gtk_box_new (GTK_ORIENTATION_VERTICAL, 4); 

    GtkWidget *tmp = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy (tmp, GTK_POLICY_NEVER,
        GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_propagate_natural_height(tmp, TRUE);
    gtk_box_pack_start (GTK_BOX (gw), tmp, FALSE, FALSE, 0);
    gtk_widget_set_hexpand (GTK_WIDGET(tmp), TRUE);
    gtk_widget_set_vexpand (GTK_WIDGET(tmp), TRUE);
    gtk_widget_show (tmp);
    gtk_container_add (GTK_CONTAINER(tmp), gw->scrollbox);
    gtk_widget_set_hexpand (GTK_WIDGET(gw->scrollbox), TRUE);
    gtk_widget_set_vexpand (GTK_WIDGET(gw->scrollbox), TRUE);
    gtk_widget_show (gw->scrollbox);

    g_signal_connect (gw->exit_butt, "clicked",
        G_CALLBACK(group_widget_exit), gw);
    g_signal_connect (gw->add_butt, "clicked",
        G_CALLBACK(group_widget_create_flashcard), gw);
    g_signal_connect (gw->quiz_butt, "clicked",
        G_CALLBACK(group_widget_take_quiz), gw);
    g_signal_connect (gw->ext_butt, "clicked",
        G_CALLBACK(group_widget_import_data), gw);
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
    gtk_box_pack_start (GTK_BOX (gw->scrollbox), widget, FALSE, FALSE, 0);
    gtk_widget_show (widget);
}

void group_widget_delete_flashcard (FlashcardEdit *fe, GroupWidget *gw) {
    topic_group_remove_flashcard(gw->topic_group, fe->flash);
    gtk_widget_destroy (GTK_WIDGET (fe));
}

void group_widget_flashcard_edited( FlashcardEdit *fe, GroupWidget *gw) {

}

void group_widget_create_flashcard (GtkWidget *widget, GroupWidget *gw) {
    Flashcard *flash = flashcard_new();
    group_widget_add_flashcard(flash, gw);
    topic_group_add_flashcard(gw->topic_group, flash);
}

void group_widget_take_quiz (GtkWidget *widget, GroupWidget *gw) {
    if (gw->topic_group->size == 0) return;
    GtkWidget *quiz = quiz_new (gw->topic_group, 5);
    add_new_focused_child_to_queue(quiz); // TEMP hack
    g_signal_emit (gw, group_widget_signals[SUBWIDGET_OPENED], 0);
}

void group_widget_import_data_response (GtkDialog *dia, gint res, gpointer data) {
    GroupWidget *gw = (GroupWidget*)data;
    if (res == -3) {
        GtkFileChooser *chooser = GTK_FILE_CHOOSER (dia);
        gchar *filepath = gtk_file_chooser_get_filename (chooser);
        import_from_file(filepath, gw->topic_group);
    }
    gtk_widget_destroy (GTK_WIDGET (dia));
}

void group_widget_import_data (GtkWidget *widget, GroupWidget *gw) {
    GtkDialog *file_dialog = gtk_file_chooser_dialog_new
        ("Select file to import", gw, GTK_FILE_CHOOSER_ACTION_OPEN, ("_Cancel"),
         GTK_RESPONSE_CANCEL, ("_Open"), GTK_RESPONSE_ACCEPT, NULL);
    gtk_widget_show (GTK_WIDGET (file_dialog));
    g_signal_connect (GTK_DIALOG (file_dialog), "response",
        G_CALLBACK (group_widget_import_data_response), gw);
}

void group_widget_exit (GtkWidget *widget, GroupWidget *gw) {
    g_signal_emit (gw, group_widget_signals[WIDGET_EXIT], 0);
}
