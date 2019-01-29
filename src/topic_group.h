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

struct _TopicGroup {
    GTree *flashcards;
    gint id;
    guint size;
    GString *name;
    GString *desc;
};

TopicGroup* topic_group_new                 ();
TopicGroup* topic_group_new_with_id         (guint id);
void topic_group_destroy                    (TopicGroup *t);
void topic_group_set_name                   (TopicGroup *t,
                                             const gchar      *s);
void topic_group_set_description            (TopicGroup *t,
                                             const gchar      *s);
void topic_group_add_flashcard              (TopicGroup *t,
                                             Flashcard  *f);
void topic_group_remove_flashcard           (TopicGroup *t,
                                             Flashcard  *f);
void topic_group_remove_flashcard_by_id     (TopicGroup *t,
                                             guint      id);
Flashcard* topic_group_get_flashcard_by_id  (TopicGroup *t,
                                             guint      id);
void for_flashcard_in_topic_group           (TopicGroup *t,
                                             void       (*f)(Flashcard*,
                                                             gpointer),
                                             gpointer   data);

#endif // TOPIC_GROUP_H

