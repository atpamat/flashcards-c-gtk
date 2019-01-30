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

#ifndef FLASHCARD_EDIT_H
#define FLASHCARD_EDIT_H

#include "glib.h"

#include "flashcard.h"

G_BEGIN_DECLS

#define TYPE_FLASH_EDIT                 (flashcard_edit_get_type ())
#define FLASH_EDIT(obj)               (G_TYPE_CHECK_INSTANCE_CAST ((obj), TYPE_FLASH_EDIT, FlashcardEdit))
#define FLASH_EDIT_CLASS(klass)        (G_TYPE_CHECK_CLASS_CAST ((klass), TYPE_FLASH_EDIT, FlashcardEditClass))
#define IS_FLASH_EDIT(obj)            (G_TYPE_CHECK_INSTANCE_TYPE ((obj), TYPE_FLASH_EDIT))
#define IS_FLASH_EDIT_CLASS(klass)    (G_TYPE_CHECK_CLASS_TYPE ((klass), TYPE_FLASH_EDIT))
#define FLASH_EDIT_GET_CLASS(obj)     (G_TYPE_INSTANCE_GET_CLASS ((obj), TYPE_FLASH_EDIT, FlashcardEditClass))

typedef struct _FlashcardEdit FlashcardEdit;
typedef struct _FlashcardEditClass FlashcardEditClass;

/**
 * FlashcardEdit is a widget that displays the preview of a Flashcard
 * and allows its' edition.
 *
 * Signals:
 * "flashcard_edited": emitted when user approves modification of
 * flashcard
 * "flashcard_delete": emitted when user requests deletion of a flashcard
 */
struct _FlashcardEdit {
    GtkBox parent_instance;
    
    Flashcard *flash;

    GtkWidget *widget_stack;
    GtkWidget *preview_box;
    GtkWidget *mem_box;
    GtkWidget *progress_bar;
    GtkWidget *progress_label;
    GtkWidget *details;
    GtkWidget *buttons_box;
    GtkWidget *edit_button;
    GtkWidget *del_button;

    GtkWidget *file_chooser;
    GtkWidget *edit_box;
    GtkWidget *save_button;
    GtkWidget *exit_button;
    GtkTextBuffer *obverse;
    GtkTextBuffer *reverse;
    GtkWidget *image_button;
    GtkWidget *rimage_button;
};

struct _FlashcardEditClass {
    GtkBoxClass parent_class;
};

GType           flashcard_edit_type(void) G_GNUC_CONST;

/**
 * flashcard_edit_new:
 * @f: flashcard which shall be represented by FlashcardEdit widget
 * \return new FlashcardEdit object
 */
GtkWidget*      flashcard_edit_new        (Flashcard *f);

G_END_DECLS

#endif // FLASHCARD_EDIT_H
