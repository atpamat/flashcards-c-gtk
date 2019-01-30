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

#include "config.h"

guint lst_flash = 0;
guint lst_group = 0;

guint flashcard_new_id() {
    return ++lst_flash;
}

guint topic_group_new_id() {
    return ++lst_group;
}

void set_last_flash(guint id) {
    lst_flash = id;
}

void set_last_group(guint id) {
    lst_group = id;
}


// TEMPORARY HACK
GQueue *queue;
void init_subwidget_queue() {
    queue = g_queue_new();
}
void free_subwidget_queue() {
    g_queue_free(queue);
}
void add_new_focused_child_to_queue(gpointer widget) {
    g_queue_insert_after(queue, NULL, widget);
}
gpointer remove_focused_child_from_queue () {
    return g_queue_pop_head (queue);
}
