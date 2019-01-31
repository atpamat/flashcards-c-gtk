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

#ifndef TOPIC_GROUP_H
#define TOPIC_GROUP_H

#include "glib.h"
#include "flashcard.h"

typedef struct _TopicGroup TopicGroup;

/**
 * TopicGroup is a container for flashcards added
 * by user to the same category
 */
struct _TopicGroup {
    GTree *flashcards;
    gint id;
    guint size;
    GString *name;
    GString *desc;
};

/**
 * topic_group_new:
 * \returns new TopicGroup object
 */
TopicGroup* topic_group_new                 ();

/**
 * topic_group_new_with_id:
 * @id
 * \returns new TopicGroup object with specified @id
 */
TopicGroup* topic_group_new_with_id         (guint id);

/**
 * topic_group_destroy:
 * @t: TopicGroup to destroy
 *
 * frees memory allocated by @t
 * TODO free memory allocated to all flashcards in @t
 */
void topic_group_destroy                    (TopicGroup *t);

/**
 * topic_group_set_name:
 * @t: TopicGroup object to modify
 * @s: string to set as title for @t
 */
void topic_group_set_name                   (TopicGroup *t,
                                             const gchar      *s);

/**
 * topic_group_set_description:
 * similar to topic_group_set_name()
 */
void topic_group_set_description            (TopicGroup *t,
                                             const gchar      *s);

/**
 * topic_group_add_flashcard:
 * @t: TopicGroup
 * @f: Flashcard to add to @t
 */
void topic_group_add_flashcard              (TopicGroup *t,
                                             Flashcard  *f);

/**
 * topic_group_remove_flashcard:
 * @t: TopicGroup object
 * @f: Flashcard to remove from @t
 */
void topic_group_remove_flashcard           (TopicGroup *t,
                                             Flashcard  *f);

/**
 * topic_group_remove_flashcard_by_id:
 * @t: TopicGroup
 * @id
 *
 * removes flashcard with @id from @t
 */
void topic_group_remove_flashcard_by_id     (TopicGroup *t,
                                             guint      id);

/**
 * topic_group_get_flashcard_by_id:
 * @t: TopicGroup
 * @id
 * \returns flashcard with @id stored in @t
 */
Flashcard* topic_group_get_flashcard_by_id  (TopicGroup *t,
                                             guint      id);

/**
 * for_flashcard_in_topic_group:
 * @t: TopicGroup
 * @f: function
 * @data: data to pass as second argument to @f
 *
 * executes @f on every flashcard in @t
 */
void for_flashcard_in_topic_group           (TopicGroup *t,
                                             void       (*f)(Flashcard*,
                                                             gpointer),
                                             gpointer   data);

#endif // TOPIC_GROUP_H

