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

#ifndef WINDOW_H
#define WINDOW_H

#include "gtk/gtk.h"
#include "glib.h"

// @TEMP
#include "flashcard.h"
#include "topic_group.h"
#include "group_list.h"
GtkWidget *main_window, *button, *button_box;
GtkWidget *flashcard_group;
GtkWidget *quiz;
TopicGroup *tg;
GTree *topic_tree;
Flashcard *flash;
GroupList *gl;

/** \brief Main window widget
 */
GtkWidget* main_window_new();
#endif //WINDOW_H
