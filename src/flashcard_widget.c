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

#include "gdk/gdk.h"

#include "flashcard_widget.h"
#include "file_management.h"

/**
 * shows reverse side of @fcwidget below obverse side
 * adds buttons for scoring user's knowledge
 */
void show_reverse(GtkWidget *widget, FlashcardWidget *fcwidget);
/**
 * adds @score to flashcard's retention
 */
void answer_result(FlashcardWidget *fcwidget, gint score);
/**
 * callback of "click" signal from button corresponding to correct
 * answer. Adds 10 points to retention.
 */
void answer_correct(GtkWidget *widget, FlashcardWidget *fcwidget);
/**
 * Analogic to answer_correct. Removes 20 points.
 */
void answer_incorrect(GtkWidget *widget, FlashcardWidget *fcwidget);
/**
 * resets FlashcardWidget to original state and removes 
 * flashcard data in preparation for assigning new flashcard
 */
void flashcard_widget_clear(FlashcardWidget *fcwidget);
/**
 * limits the size of image @widget so as not to exceed the
 * window borders
 */
void resize_image(GtkWidget *window, GtkWidget *widget);

enum {
    SCORE_ASSIGNED,
    LAST_SIGNAL
};

static guint fcwidget_signals[LAST_SIGNAL] = { 0 };

G_DEFINE_TYPE(FlashcardWidget, flashcard_widget, GTK_TYPE_BOX)

static void flashcard_widget_class_init(FlashcardWidgetClass *klass) {
    GObjectClass *gobject_class;
    GtkWidgetClass *widget_class;
    //GtkContainerClass *container_class;
    
    gobject_class = G_OBJECT_CLASS (klass);
    widget_class = (GtkWidgetClass*) klass;
    //container_class = GTK_CONTAINER_CLASS (klass);

    //gobject_class->dispose = flashcard_widget_dispose; // gtkbutton.c:203

    /**
     * FlashcardWidget::score_assigned:
     * @widget: the object that received the signal
     *
     * Emitted when flashcard gets assigned a score
     */
    fcwidget_signals[SCORE_ASSIGNED] = 
        g_signal_new ("score_assigned",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0, //G_STRUCT_OFFSET (FlashcardWidgetClass, score_assigned),
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);

    gtk_widget_class_set_css_name (widget_class, "flashcard_widget");
}

static void flashcard_widget_init(FlashcardWidget *fcwidget) {
    gtk_orientable_set_orientation (GTK_ORIENTABLE (fcwidget),
                                    GTK_ORIENTATION_VERTICAL);

    fcwidget->flashcard = NULL;
    fcwidget->obverse = gtk_label_new (NULL);
    gtk_label_set_line_wrap(GTK_LABEL (fcwidget->obverse), TRUE);
    fcwidget->reverse = gtk_label_new (NULL);
    gtk_label_set_line_wrap(GTK_LABEL (fcwidget->reverse), TRUE);
    fcwidget->image = gtk_image_new ();
    fcwidget->rimage = gtk_image_new ();

    fcwidget->separator = gtk_separator_new (GTK_ORIENTATION_HORIZONTAL);

    GtkWidget *tmp = gtk_scrolled_window_new (NULL, NULL);
    gtk_scrolled_window_set_policy(tmp, GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_propagate_natural_height(tmp, TRUE);
    gtk_widget_set_hexpand (GTK_WIDGET(tmp), FALSE);
    gtk_box_pack_start (GTK_BOX (fcwidget), tmp, FALSE, FALSE, 0);
    gtk_widget_show (tmp);

    GtkWidget *tmpbox = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_hexpand (GTK_WIDGET(tmpbox), FALSE);
    gtk_container_add (GTK_CONTAINER (tmp), tmpbox);
    gtk_widget_show(tmpbox);

    gtk_box_pack_start(GTK_BOX (tmpbox), fcwidget->obverse, FALSE, FALSE, 0);
    gtk_widget_show(fcwidget->obverse);
    gtk_box_pack_start(GTK_BOX (tmpbox), fcwidget->image, FALSE, FALSE, 0);
    gtk_widget_set_hexpand(GTK_WIDGET(fcwidget->image), FALSE);
    gtk_widget_hide(fcwidget->image);
    gtk_box_pack_start(GTK_BOX (tmpbox), fcwidget->separator,
        FALSE, FALSE, 0);
    gtk_widget_hide(fcwidget->separator);
    gtk_box_pack_start(GTK_BOX (tmpbox), fcwidget->reverse, FALSE, FALSE, 0);
    gtk_widget_hide(fcwidget->reverse);
    gtk_box_pack_start(GTK_BOX (tmpbox), fcwidget->rimage, FALSE, FALSE, 0);
    gtk_widget_set_hexpand(GTK_WIDGET(fcwidget->rimage), FALSE);
    gtk_widget_hide(fcwidget->reverse);

    fcwidget->action_bar = gtk_action_bar_new ();
    fcwidget->rev_butt = gtk_button_new_with_label ("Show Reverse");
    gtk_action_bar_pack_start(GTK_ACTION_BAR (fcwidget->action_bar),
        fcwidget->rev_butt);
    //g_signal_connect (fcwidget->rev_butt, "clicked", G_CALLBACK (assign_score),
    g_signal_connect (fcwidget->rev_butt, "clicked",
        G_CALLBACK (show_reverse), fcwidget);
    gtk_widget_show(fcwidget->rev_butt);
    fcwidget->cor_butt = gtk_button_new_with_label ("I knew this!");
    fcwidget->wro_butt = gtk_button_new_with_label ("I was wrong");
    g_signal_connect (fcwidget->cor_butt, "clicked",
        G_CALLBACK (answer_correct), fcwidget);
    g_signal_connect (fcwidget->wro_butt, "clicked",
        G_CALLBACK (answer_incorrect), fcwidget);
    g_signal_connect(GTK_CONTAINER(tmp), "check-resize",
		   G_CALLBACK(resize_image), (gpointer) fcwidget->image);

    gtk_widget_hide(fcwidget->cor_butt);
    gtk_widget_hide(fcwidget->wro_butt);
    gtk_action_bar_pack_start(GTK_ACTION_BAR (fcwidget->action_bar),
        fcwidget->wro_butt);
    gtk_action_bar_pack_start(GTK_ACTION_BAR (fcwidget->action_bar),
        fcwidget->cor_butt);
    gtk_box_pack_end(GTK_BOX (fcwidget), fcwidget->action_bar,
        FALSE, FALSE, 0);
    gtk_widget_show(fcwidget->action_bar);
}


GtkWidget* flashcard_widget_new(Flashcard *fc) {
    GtkWidget* widget = g_object_new (TYPE_FLASHCARD_WIDGET, 0);
    FlashcardWidget* fcwidget = FLASHCARD_WIDGET (widget);
    flashcard_widget_set (fcwidget, fc);

    return widget;
}

void flashcard_widget_free(FlashcardWidget *fcwidget) {
    // gtk_widget_destroy ommited as GTK claims to remove all children
    // of a container
    gtk_widget_destroy (GTK_WIDGET (fcwidget));
}

void show_reverse(GtkWidget *widget, FlashcardWidget *fcwidget) {
    if (fcwidget == NULL) return;
    gtk_widget_hide (fcwidget->rev_butt);
    //timer
    gtk_widget_show (fcwidget->separator);
    gtk_widget_show (fcwidget->reverse);
    GString *filepath = g_string_new ("");
    if (fcwidget->flashcard->image_flags & HAS_REVERSE_IMAGE &&
        get_filepath(filepath, fcwidget->flashcard->rimage->str) == TRUE) {
        gtk_image_set_from_file (GTK_IMAGE (fcwidget->rimage), filepath->str);
        gtk_widget_set_hexpand (GTK_WIDGET(fcwidget->rimage), FALSE);
        gtk_widget_show(fcwidget->rimage);
        resize_image (fcwidget, fcwidget->rimage);
    }
    g_string_free (filepath, TRUE);
    gtk_widget_show (fcwidget->cor_butt);
    gtk_widget_show (fcwidget->wro_butt);
}

void answer_result(FlashcardWidget *fcwidget, gint score) {
    fcwidget->score_assigned = score;
    flashcard_change_score(fcwidget->flashcard, score);
    g_signal_emit (fcwidget, fcwidget_signals[SCORE_ASSIGNED], 0);
}

void answer_correct(GtkWidget *widget, FlashcardWidget *fcwidget) {
    answer_result (fcwidget, 10); // add timer and speed bonus
}

void answer_incorrect(GtkWidget *widget, FlashcardWidget *fcwidget) {
    answer_result (fcwidget, -20);
}

void flashcard_widget_clear (FlashcardWidget *fcwidget) {
    fcwidget->flashcard = NULL;
    gtk_label_set_markup (GTK_LABEL (fcwidget->obverse), "");
    gtk_label_set_markup (GTK_LABEL (fcwidget->reverse), "");
    gtk_image_clear (GTK_IMAGE (fcwidget->image));
    gtk_image_clear (GTK_IMAGE (fcwidget->rimage));

    gtk_widget_show (fcwidget->rev_butt);
    gtk_widget_hide (fcwidget->image);
    gtk_widget_hide (fcwidget->reverse);
    gtk_widget_hide (fcwidget->rimage);
    gtk_widget_hide (fcwidget->cor_butt);
    gtk_widget_hide (fcwidget->wro_butt);
    gtk_widget_hide (fcwidget->separator);
}

void flashcard_widget_set (FlashcardWidget *fcwidget, Flashcard *fc) {
    flashcard_widget_clear (fcwidget);
    if (fc == NULL) return;
    fcwidget->flashcard = fc;
    fcwidget->score_assigned = 0;
    
    gtk_label_set_markup (GTK_LABEL (fcwidget->obverse), fc->obverse->str);
    gtk_label_set_markup (GTK_LABEL (fcwidget->reverse), fc->reverse->str);

    GString *filepath = g_string_new("");
    if (fc->image_flags & HAS_FRONT_IMAGE &&
        get_filepath(filepath, fc->image->str) == TRUE) {
        gtk_image_set_from_file (GTK_IMAGE (fcwidget->image), filepath->str);
        gtk_widget_show(fcwidget->image);
        resize_image(fcwidget, fcwidget->image);
    }
    g_string_free (filepath, TRUE);
}

void resize_image(GtkWidget *window, GtkWidget *image) {
    gint width = gtk_widget_get_allocated_width (window) * 0.8;
    GdkPixbuf *pixbuf = gtk_image_get_pixbuf (GTK_IMAGE (image));
    gint iwidth = gdk_pixbuf_get_width(pixbuf);
    if (width < iwidth) {
        gint scaled_height = gdk_pixbuf_get_height(pixbuf);
        scaled_height = width*scaled_height/iwidth;
        GdkPixbuf *newpixbuf;
        newpixbuf = gdk_pixbuf_scale_simple(pixbuf,
            width, scaled_height, GDK_INTERP_BILINEAR);
        gtk_image_set_from_pixbuf(GTK_IMAGE (image), newpixbuf);
        g_object_unref(newpixbuf);
    }
}
