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

// @TODO readd flashcard after answering it with slightly increased retention
// so it doesn't instantly get selected

#include "quiz.h"

/**
 * emits "quit" signal when user finishes the @quiz
 */
void finish_quiz(GtkWidget *widget, Quiz *quiz);
/**
 * called when last question from quiz is answered
 * shows the button to finish quiz
 */
void quiz_ended (Quiz *quiz);
/**
 * callback of "score_assigned" signal from GroupWidget
 * continues to next flashcard or calls quiz_ended if
 * user answered enough questions
 */
void flashcard_scored (GtkWidget *widget, Quiz *quiz);
/**
 * adds Flashcard @f to the pool of flashcards from where
 * next ones will be drawn
 */
void add_flashcard_to_random_pool(Flashcard *f, gpointer data);
/**
 * displays Flashcard @f as next question
 */
void quiz_set_current_flashcard (Quiz *q, Flashcard *f);

enum {
    QUIZ_FINISHED,
    SUBWIDGET_OPENED,
    LAST_SIGNAL
};

static guint quiz_signals[LAST_SIGNAL] = { 0 };

G_DEFINE_TYPE(Quiz, quiz, GTK_TYPE_BOX)

static void quiz_class_init(QuizClass *klass) {
    GObjectClass *gobject_class;
    GtkWidgetClass *widget_class;

    gobject_class = G_OBJECT_CLASS (klass);
    widget_class = (GtkWidgetClass*) klass;

    /**
     * Quiz::quiz_finished
     * @widget: the object that received the signal
     * 
     * Emitted when all flashcards are reviewed and user exits the quiz
     */
    quiz_signals[QUIZ_FINISHED] =
        g_signal_new ("quit",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);
    quiz_signals[SUBWIDGET_OPENED] =
        g_signal_new ("subwidget_opened",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);

    gtk_widget_class_set_css_name (widget_class, "quiz_widget");
}

static void quiz_init(Quiz *quiz) {
    gtk_orientable_set_orientation (GTK_ORIENTABLE (quiz),
                                    GTK_ORIENTATION_VERTICAL);
    gtk_widget_set_hexpand (GTK_WIDGET(quiz), TRUE);
    gtk_widget_set_vexpand (GTK_WIDGET(quiz), TRUE);

    quiz->topic_group = NULL;
    quiz->name = g_string_new ("");
    quiz->current_fc = NULL;
    quiz->random_pool = NULL;

    quiz->flashcard_widget = flashcard_widget_new (NULL);
    quiz->header_bar = gtk_header_bar_new ();
    gtk_header_bar_set_title(GTK_HEADER_BAR(quiz->header_bar), "Quiz");
    quiz->finish_button = gtk_button_new_with_label ("Finish Quiz");

    gtk_box_pack_start (GTK_BOX (quiz), quiz->header_bar, FALSE, FALSE, 0);
    gtk_widget_show (quiz->header_bar);
    gtk_box_pack_end (GTK_BOX (quiz), quiz->flashcard_widget, FALSE, FALSE, 0);
    gtk_widget_show (quiz->flashcard_widget);
    gtk_box_pack_end (GTK_BOX (quiz), quiz->finish_button, FALSE, FALSE, 0);
    gtk_widget_hide (quiz->finish_button);

    g_signal_connect (quiz->flashcard_widget, "score_assigned",
        G_CALLBACK (flashcard_scored), quiz);
    g_signal_connect (quiz->finish_button, "clicked",
        G_CALLBACK (finish_quiz), quiz);
}

GtkWidget* quiz_new (TopicGroup *tg, guint questions_count) {
    GtkWidget *widget = g_object_new (TYPE_QUIZ, 0);
    Quiz *quiz = QUIZ (widget);
    quiz_set_group (quiz, tg);
    quiz->questions_count = questions_count;
    quiz->answered = 0;
    
    return widget;
}

void quiz_free (Quiz *quiz) {
    random_chooser_free(quiz->random_pool);
    g_string_free (quiz->name, TRUE);
    gtk_widget_destroy (GTK_WIDGET (quiz));
}

void finish_quiz (GtkWidget *widget, Quiz *quiz) {
    g_signal_emit (quiz, quiz_signals[QUIZ_FINISHED], 0);
}

void quiz_ended (Quiz *quiz) {
    gtk_widget_hide (GTK_WIDGET (quiz->flashcard_widget));
    // @TODO add stats entry to TopicGroup
    // @TODO add label with score 
    gtk_widget_show (GTK_WIDGET (quiz->finish_button));
}

void flashcard_scored (GtkWidget *widget, Quiz *quiz) {
    Flashcard *f = FLASHCARD_WIDGET (quiz->flashcard_widget)->flashcard;
    gint retention_key =
        FLASHCARD_WIDGET (quiz->flashcard_widget)->score_assigned;
    retention_key = -f->retention + 15;
    random_chooser_insert(quiz->random_pool, retention_key, f);

    quiz_set_current_flashcard(quiz, random_chooser_get(quiz->random_pool));
    if (++quiz->answered >= quiz->questions_count)
        quiz_ended(quiz);
    gtk_header_bar_set_subtitle (GTK_HEADER_BAR(quiz->header_bar),
        g_strdup_printf("%d/%d", quiz->answered, quiz->questions_count));
}

void add_flashcard_to_random_pool(Flashcard *f, gpointer data) {
    Quiz *quiz = (Quiz*)data;
    random_chooser_insert(quiz->random_pool, -f->retention, f);
}

void quiz_set_current_flashcard (Quiz *q, Flashcard *f) {
    q->current_fc = f;
    flashcard_widget_set (FLASHCARD_WIDGET (q->flashcard_widget), f);
}

void quiz_set_group (Quiz *quiz, TopicGroup *tg) {
    if (tg == NULL) return;
    quiz->random_pool = random_chooser_init (tg->size);
    for_flashcard_in_topic_group (tg, &add_flashcard_to_random_pool, quiz);
    quiz_set_current_flashcard(quiz, random_chooser_get(quiz->random_pool));
}
