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

#ifndef CONFIG_H
#define CONFIG_H

#include "glib.h"

/**
 * This module provides a way to determine which id can
 * be assigned to next flashcard or topic group
 *
 * "Temporarily" it also acts as a window between WidgetStack
 * and GtkWidgets to pass new widgets
 * TODO: Create new abstract widget which will store the
 * child it wants to display
 */

/**
 * flashcard_new_id:
 * \return new, unique id
 * To ensure that the id is unique before calling flashcard_new_id()
 * set_last_flash() should be used (after reading database).
 */
guint flashcard_new_id();

/**
 * topic_group_new_id()
 * Analogically to flashcard_new_id()
 */
guint topic_group_new_id();

/**
 * set_last_flash:
 * @id: all ids returned by flashcard_new_id() will be higher than
 * this value
 */
void set_last_flash(guint id);

/**
 * set_last_group:
 * Analogical to set_last_flash()
 */
void set_last_group(guint id);

// TEMPORARY HACK
/**
 * init_subwidget_queue:
 * Initializes empty queue for use by WidgetStack.
 * Should be called before add_new_focused_child_to_queue()
 * Initialized queue should be freed with
 * free_subwidget_queue()
 */
void init_subwidget_queue();

void free_subwidget_queue();

/**
 * add_new_focused_child_to_queue:
 * @widget: widget to be added to queue
 *
 * Adds @widget to queue for easy acces by WidgetStack
 */
void add_new_focused_child_to_queue (gpointer widget);

/**
 * remove_focused_child_from_queue:
 * \return retrieves from queue least recently added widget
 *
 * Is called by WidgetStack after receiving 'subwidget_added'
 * signal
 */
gpointer remove_focused_child_from_queue ();

#endif // CONFIG_H
