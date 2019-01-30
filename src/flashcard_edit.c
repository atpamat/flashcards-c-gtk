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

#include "flashcard_edit.h"
#include "file_management.h"

/**
 * callback of "clicked" signal from edit_button
 * shows edition options for flashcard and hides its' preview
 */
void flashcard_edit_edit_mode (GtkWidget *widget, FlashcardEdit *data);
void flashcard_edit_edit_mode_exit (GtkWidget *widget, FlashcardEdit *data);
/**
 * callback of "clicked" signal from del_button
 * emits "flashcard_delete" signal
 */
void flashcard_edit_delete_request (GtkWidget *widget, FlashcardEdit *data);
/**
 * callback of "clicked" signal from save_button
 * stores changes into flashcard
 * emits "flashcard_update"
 */
void flashcard_edit_save_changes (GtkWidget *widget, FlashcardEdit *data);
/**
 * retrieves path to image from GtkFileChooser widget
 */
gchar *flashcard_edit_get_image (GtkFileChooser *filechooser);
/**
 * updates @fe with details from stored Flashcard
 */
void flashcard_edit_update (FlashcardEdit *fe);

enum {
    FLASHCARD_EDITED,
    FLASHCARD_DELETE,
    LAST_SIGNAL
};

static guint flashcard_edit_signals[LAST_SIGNAL] = { 0 };

G_DEFINE_TYPE(FlashcardEdit, flashcard_edit, GTK_TYPE_BOX)

static void flashcard_edit_class_init(FlashcardEditClass *klass) {
    GObjectClass *gobject_class;
    GtkWidgetClass *widget_class;

    gobject_class = G_OBJECT_CLASS (klass);
    widget_class = (GtkWidgetClass*) klass;

    /**
     * FlashcardEdit::flashcard_edited
     * @widget: the object that received the signal
     *
     * Emitted when flashcard details change
     */
    flashcard_edit_signals[FLASHCARD_EDITED] =
        g_signal_new ("flashcard_edited",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);

    /**
     * FlashcardEdit::flashcard_delete
     * @widget: the object that received the signal
     *
     * Request to delete the flashcard
     */
    flashcard_edit_signals[FLASHCARD_DELETE] =
        g_signal_new ("flashcard_delete",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);

    gtk_widget_class_set_css_name (widget_class, "flashcard_edit_widget");
}

static void flashcard_edit_init(FlashcardEdit *fe) {
    gtk_orientable_set_orientation (GTK_ORIENTABLE (fe),
                                    GTK_ORIENTATION_HORIZONTAL);

    fe->preview_box = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 8);
    fe->mem_box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 4);
    fe->progress_bar = gtk_level_bar_new_for_interval (0.0, 100.0);
    fe->progress_label = gtk_label_new ("");
    fe->details = gtk_label_new ("");
    gtk_label_set_line_wrap(GTK_LABEL (fe->details), TRUE);
    fe->buttons_box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 4);
    fe->edit_button = gtk_button_new_with_label ("Edit");
    fe->del_button = gtk_button_new_with_label ("Delete");
    fe->save_button = gtk_button_new_with_label ("Save Changes");
    fe->exit_button = gtk_button_new_with_label ("Cancel");
    fe->obverse = gtk_text_buffer_new (NULL);
    fe->reverse = gtk_text_buffer_new (NULL);
    fe->image_button = gtk_file_chooser_button_new ("Select front-card image",
        GTK_FILE_CHOOSER_ACTION_OPEN);
    fe->rimage_button = gtk_file_chooser_button_new ("Select back-card image",
        GTK_FILE_CHOOSER_ACTION_OPEN);
    GtkFileFilter *file_filter = gtk_file_filter_new();
    gtk_file_filter_add_pixbuf_formats (file_filter);
    gtk_file_chooser_add_filter (GTK_FILE_CHOOSER (fe->image_button),
        file_filter);
    gtk_file_chooser_add_filter (GTK_FILE_CHOOSER (fe->rimage_button),
        file_filter);
    // add labels before image buttons

    GtkWidget *temp = gtk_label_new ("memorized");
    gtk_box_pack_start(GTK_BOX (fe), fe->preview_box, FALSE, FALSE, 8);
    gtk_widget_show (fe->preview_box);
    gtk_box_pack_start(GTK_BOX (fe->preview_box), fe->mem_box, FALSE, FALSE,0);
    gtk_widget_show (fe->mem_box);
    gtk_box_pack_end(GTK_BOX (fe->mem_box), temp, FALSE, FALSE, 0);
    gtk_widget_show (temp);
    gtk_box_pack_end(GTK_BOX (fe->mem_box), fe->progress_bar, FALSE, FALSE, 0);
    gtk_widget_show (fe->progress_bar);
    gtk_box_pack_start(GTK_BOX (fe->mem_box), fe->progress_label, FALSE,
        FALSE, 0);
    gtk_widget_show (fe->progress_label);

    gtk_box_pack_start(GTK_BOX (fe->preview_box), fe->details, FALSE,
        FALSE, 0);
    gtk_widget_show (fe->details);
    gtk_box_pack_end(GTK_BOX (fe), fe->buttons_box, FALSE, FALSE, 0);
    gtk_widget_show (fe->buttons_box);
    gtk_box_pack_start(GTK_BOX (fe->buttons_box), fe->edit_button, FALSE,
        FALSE, 0);
    gtk_box_pack_start(GTK_BOX (fe->buttons_box), fe->del_button, FALSE,
        FALSE, 0);
    gtk_box_pack_start(GTK_BOX (fe->buttons_box), fe->save_button, FALSE,
        FALSE, 0);
    gtk_box_pack_start(GTK_BOX (fe->buttons_box), fe->exit_button, FALSE,
        FALSE, 0);
    gtk_widget_show (fe->edit_button);
    gtk_widget_show (fe->del_button);
    gtk_widget_hide (fe->save_button);
    gtk_widget_hide (fe->exit_button);

    fe->edit_box = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_pack_start(GTK_BOX (fe), fe->edit_box, FALSE, FALSE, 0);
    gtk_widget_hide (fe->edit_box);
    GtkWidget *tempview = gtk_box_new (GTK_ORIENTATION_VERTICAL, 8);
    gtk_box_pack_start(GTK_BOX (fe->edit_box), tempview, FALSE, FALSE, 0);
    gtk_widget_show (tempview);
    temp = gtk_text_view_new_with_buffer (fe->obverse);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW (temp), GTK_WRAP_WORD);
    gtk_widget_set_hexpand (GTK_WIDGET (temp), TRUE);
    gtk_widget_set_hexpand (GTK_WIDGET(temp), TRUE);
    gtk_box_pack_start(GTK_BOX (tempview), temp, FALSE, FALSE, 0);
    gtk_widget_show (temp);
    gtk_widget_set_hexpand (GTK_WIDGET(temp), TRUE);
    temp = gtk_text_view_new_with_buffer (fe->reverse);
    gtk_widget_set_hexpand (GTK_WIDGET (temp), TRUE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW (temp), GTK_WRAP_WORD);
    gtk_box_pack_start(GTK_BOX (tempview), temp, FALSE, FALSE, 0);
    gtk_widget_show (temp);
    tempview = gtk_box_new (GTK_ORIENTATION_VERTICAL, 8);
    gtk_box_pack_start(GTK_BOX (fe->edit_box), tempview, FALSE, FALSE, 0);
    gtk_widget_show (tempview);
    gtk_box_pack_start(GTK_BOX (tempview), fe->image_button, FALSE, FALSE, 0);
    gtk_widget_show (fe->image_button);
    gtk_box_pack_start(GTK_BOX (tempview), fe->rimage_button, FALSE, FALSE, 0);
    gtk_widget_show (fe->rimage_button);

    g_signal_connect (fe->edit_button, "clicked",
        G_CALLBACK(flashcard_edit_edit_mode), fe);
    g_signal_connect (fe->del_button, "clicked",
        G_CALLBACK(flashcard_edit_delete_request), fe);
    g_signal_connect (fe->save_button, "clicked",
        G_CALLBACK(flashcard_edit_save_changes), fe);
    g_signal_connect (fe->exit_button, "clicked",
        G_CALLBACK(flashcard_edit_edit_mode_exit), fe);
}

GtkWidget* flashcard_edit_new (Flashcard *f) {
    GtkWidget *widget = g_object_new (TYPE_FLASH_EDIT, 0);
    FlashcardEdit *fe = FLASH_EDIT (widget);
    fe->flash = f;
    flashcard_edit_update (fe);

    return widget;
}

void flashcard_edit_update (FlashcardEdit *fe) {
    Flashcard *f = fe->flash;

    gdouble memorized = (gdouble)f->retention;
    if (memorized < 0) memorized = 0.0;
    gtk_level_bar_set_value (GTK_LEVEL_BAR (fe->progress_bar), memorized);
    gtk_label_set_text (GTK_LABEL (fe->progress_label),
        g_strdup_printf("%d", f->retention));

    gtk_label_set_text (GTK_LABEL (fe->details), f->obverse->str);
    gtk_text_buffer_set_text(fe->obverse, f->obverse->str, -1);
    gtk_text_buffer_set_text(fe->reverse, f->reverse->str, -1);

    GString *filepath = g_string_new ("");
    GError *err = NULL;
    if (get_filepath(filepath, fe->flash->image->str)) {
        GFile *file = g_file_new_for_path (filepath->str);
        gtk_file_chooser_set_file (GTK_FILE_CHOOSER (fe->image_button),
            file, &err);
        if (err != NULL) {
            g_print (err->message);
            g_error_free (err);
        }
        g_object_unref(file);
    }
    if (get_filepath(filepath, fe->flash->rimage->str)) {
        GFile *file = g_file_new_for_path (filepath->str);
        gtk_file_chooser_set_file (GTK_FILE_CHOOSER (fe->rimage_button),
            file, &err);
        if (err != NULL) {
            g_print (err->message);
            g_error_free (err);
        }
        g_object_unref(file);
    }
    g_string_free (filepath, TRUE);
}

void flashcard_edit_edit_mode (GtkWidget *widget, FlashcardEdit *data) {
    flashcard_edit_update(data);
    gtk_widget_hide (GTK_WIDGET (data->preview_box));
    gtk_widget_hide (GTK_WIDGET (data->edit_button));
    gtk_widget_hide (GTK_WIDGET (data->del_button));
    gtk_widget_show (GTK_WIDGET (data->edit_box));
    gtk_widget_show (GTK_WIDGET (data->save_button));
    gtk_widget_show (GTK_WIDGET (data->exit_button));
}

void flashcard_edit_edit_mode_exit (GtkWidget *widget, FlashcardEdit *data) {
    gtk_widget_show (GTK_WIDGET (data->preview_box));
    gtk_widget_show (GTK_WIDGET (data->edit_button));
    gtk_widget_show (GTK_WIDGET (data->del_button));
    gtk_widget_hide (GTK_WIDGET (data->edit_box));
    gtk_widget_hide (GTK_WIDGET (data->save_button));
    gtk_widget_hide (GTK_WIDGET (data->exit_button));
}

void flashcard_edit_delete_request (GtkWidget *widget, FlashcardEdit *data) {
    g_signal_emit (data, flashcard_edit_signals[FLASHCARD_DELETE], 0);
}

void flashcard_edit_save_changes (GtkWidget *widget, FlashcardEdit *data) {
    GtkTextIter start, end;
    gtk_text_buffer_get_bounds (data->obverse, &start, &end);
    gchar *obverse = gtk_text_buffer_get_text(data->obverse,&start, &end, TRUE);
    gtk_text_buffer_get_bounds (data->reverse, &start, &end);
    gchar *reverse = gtk_text_buffer_get_text(data->reverse,&start, &end, TRUE);
    flashcard_set_sides(data->flash, obverse, reverse);

    gchar *filename = flashcard_edit_get_image(
        GTK_FILE_CHOOSER (data->image_button));
    if (filename != "") {
        flashcard_set_image(data->flash, filename);
        g_free(filename);
    }
    filename = flashcard_edit_get_image(GTK_FILE_CHOOSER (data->rimage_button));
    if (filename != "") {
        flashcard_set_rimage(data->flash, filename);
        g_free(filename);
    }

    //modify flashcard details
    flashcard_edit_update (data);
    g_signal_emit (data, flashcard_edit_signals[FLASHCARD_EDITED], 0);
    flashcard_edit_edit_mode_exit(widget, data);
}

gchar *flashcard_edit_get_image (GtkFileChooser *filechooser) {
    GFile *file = gtk_file_chooser_get_file(filechooser);
    if (file != NULL) {
        gchar *filepath = g_file_get_path(file);
        gchar *filename = g_file_get_basename(file);
        GString *newfilepath = g_string_new ("");
        gboolean status = copy_file(newfilepath, filepath, filename);
        g_free(filepath);
        g_object_unref (file);
        if (status == TRUE) return filename;
        g_free(filename);
    }
    return "";
}
