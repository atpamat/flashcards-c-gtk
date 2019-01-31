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

#include "topic_group.h"
#include "config.h"

/**
 * comparator function to pass to g_tree_foreach
 * sorts flashcards by ascending ids
 */
gint flashcards_compare_by_id(gconstpointer a, gconstpointer b);
/**
 * @data stores FlashcardTraversal objects
 * this function is a helper for for_flashcard_in_topic_group()
 * It is passed to g_tree_foreach() and then executes
 * @data->f(flashcard, @data->data) on every flashcard
 * in TopicGroup
 */
gboolean topic_group_traverse(gpointer key, gpointer value, gpointer data);

/* FlashcardTraversal
 * This structure's sole purpose is passing a function to
 * the g_tree_foreach in for_flashcard_in_topic_group()
 */
typedef struct _FlashcardTraversal {
    void (*f)(Flashcard*, gpointer);
    gpointer data;
} FlashcardTraversal;

TopicGroup* topic_group_new() {
    return topic_group_new_with_id (topic_group_new_id());
}

TopicGroup* topic_group_new_with_id (guint id) {
    TopicGroup *t = g_new(TopicGroup, 1);
    t->id = id; 
    t->name = g_string_new("");
    t->desc = g_string_new("");
    t->flashcards = g_tree_new (&flashcards_compare_by_id);
    t->size = 0;
    return t;
}

void topic_group_destory (TopicGroup *t) {
    // @TODO remove all flashcards in flashcards
    g_tree_destroy (t->flashcards);
    g_string_free (t->name, TRUE);
    g_string_free (t->desc, TRUE);
    g_free (t);
}

void topic_group_set_name (TopicGroup *t, const gchar *s) {
    g_string_assign (t->name, s);
}

void topic_group_set_description (TopicGroup *t, const gchar *s) {
    g_string_assign (t->desc, s);
}

void topic_group_add_flashcard (TopicGroup *t, Flashcard *f) {
    g_tree_insert (t->flashcards, &(f->id), f);
    (t->size)++;
}

void topic_group_remove_flashcard (TopicGroup *t, Flashcard *f) {
    g_tree_remove (t->flashcards, &(f->id));
    g_free (f);
    (t->size)--;
}

void topic_group_remove_flashcard_by_id (TopicGroup *t, guint id) {
    g_tree_remove (t->flashcards, &id);
    (t->size)--;
}

Flashcard* topic_group_get_flashcard_by_id (TopicGroup *t, guint id) {
    gpointer result =  g_tree_lookup (t->flashcards, &id);
    if (result == NULL) return NULL;
    return (Flashcard*)result;
}

void for_flashcard_in_topic_group(TopicGroup *t,
    void (*f)(Flashcard*, gpointer), gpointer data) {
    FlashcardTraversal ft = {f, data};
    g_tree_foreach(t->flashcards, topic_group_traverse, &ft); 
}

gboolean topic_group_traverse(gpointer key, gpointer value, gpointer data) {
    FlashcardTraversal *ft = (FlashcardTraversal*)data;
    ft->f(value, ft->data);
    return FALSE;
}

gint flashcards_compare_by_id(gconstpointer a, gconstpointer b) {
    gint* av = (gint*)a;
    gint* bv = (gint*)b;
    return *bv-*av;
}
