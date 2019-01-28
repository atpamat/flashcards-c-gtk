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

#ifndef FLASHCARD_WIDGET_H
#define FLASHCARD_WIDGET_H

#include "gdk/gdk.h"
#include "gtk/gtk.h"
#include "glib.h"

#include "flashcard.h"

G_BEGIN_DECLS

#define TYPE_FLASHCARD_WIDGET            (flashcard_widget_get_type ())
#define FLASHCARD_WIDGET(obj)            (G_TYPE_CHECK_INSTANCE_CAST ((obj), TYPE_FLASHCARD_WIDGET, FlashcardWidget))
#define FLASHCARD_WIDGET_CLASS(klass)    (G_TYPE_CHECK_CLASS_CAST ((klass), TYPE_FLSHCARD_WIDGET, FlashcardWidgetClass))
#define IS_FLASHCARD_WIDGET(obj)         (G_TYPE_CHECK_INSTANCE_TYPE ((obj), TYPE_FLASHCARD_WIDGET))
#define IS_FLASHCARD_WIDGET_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), TYPE_FLASHCARD_WIDGET))
#define FLASHCARD_WIDGET_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), TYPE_FLASHCARD_WIDGET, FlashcardWidgetClass))

typedef struct _FlashcardWidget FlashcardWidget;
typedef struct _FlashcardWidgetClass FlashcardWidgetClass;

struct _FlashcardWidget {
    GtkBox parent_instance;

    Flashcard *flashcard;
    gint score_assigned;

    GtkWidget *obverse;
    GtkWidget *image;
    GtkWidget *reverse;
    GtkWidget *rimage;

    GtkWidget *separator;
    GtkWidget *action_bar;
    GtkWidget *rev_butt;
    GtkWidget *cor_butt;
    GtkWidget *wro_butt;
};

struct _FlashcardWidgetClass {
    GtkBoxClass parent_class;
};

GType           flashcard_widget_get_type(void) G_GNUC_CONST;
GtkWidget*      flashcard_widget_new  (Flashcard        *fc);

void            flashcard_widget_set  (FlashcardWidget  *fcwidget,
                                       Flashcard        *fc);
void            flashcard_widget_free (FlashcardWidget  *fcwidget);

G_END_DECLS

#endif //FLASHCARD_WIDGET_H
