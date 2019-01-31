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

#ifndef QUIZ_H
#define QUIZ_H

#include "gdk/gdk.h"
#include "gtk/gtk.h"
#include "glib.h"

#include "topic_group.h"
#include "flashcard.h"
#include "flashcard_widget.h"
#include "random_chooser.h"

G_BEGIN_DECLS

#define TYPE_QUIZ               (quiz_get_type ())
#define QUIZ(obj)               (G_TYPE_CHECK_INSTANCE_CAST ((obj), TYPE_QUIZ, Quiz))
#define QUIZ_CLASS(klass)       (G_TYPE_CHECK_CLASS_CAST ((klass), TYPE_QUIZ, QuizClass))
#define IS_QUIZ(obj)            (G_TYPE_CHECK_INSTANCE_TYPE ((obj), TYPE_QUIZ))
#define IS_QUIZ_CLASS(klass)    (G_TYPE_CHECK_CLASS_TYPE ((klass), TYPE_QUIZ))
#define QUIZ_GET_CLASS(obj)     (G_TYPE_INSTANCE_GET_CLASS ((obj), TYPE_QUIZ, QuizClass))

/**
 * Quiz displays Flashcards as FlashcardWidgets
 * and controls the flow of quiz
 *
 * Signals:
 * "quit": emitted when quiz finishes
 * "subwidget_opened": emitted when Quiz creates a widget
 * which should display over it
 */
typedef struct _Quiz Quiz;
typedef struct _QuizClass QuizClass;

struct _Quiz {
    GtkBox parent_instance;

    TopicGroup *topic_group;
    GString *name;
    Flashcard *current_fc;
    RandomChooser *random_pool;
    guint answered;
    guint questions_count;

    GtkWidget *flashcard_widget;
    GtkWidget *header_bar;
    GtkWidget *finish_button;
};

struct _QuizClass {
    GtkBoxClass parent_class;
};

GType           quiz_get_type(void) G_GNUC_CONST;
/**
 * quiz_new:
 * @tg: TopicGroup from which flashcards will be chosen
 * @question_count
 * \returns new Quiz objec
 */
GtkWidget*      quiz_new        (TopicGroup     *tg,
                                 guint          questions_count);

/**
 * quiz_set_group:
 * @quiz: Quiz object
 * @tg: Topic group to set as @quiz'es Flashcard pool
 */
void            quiz_set_group  (Quiz           *quiz,
                                 TopicGroup     *tg);

G_END_DECLS

#endif // QUIZ_H
