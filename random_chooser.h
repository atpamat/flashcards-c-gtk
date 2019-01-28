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

#ifndef RANDOM_CHOOSER_H
#define RANDOM_CHOOSER_H

#include "glib.h"

#include "priority_queue.h"

typedef struct _RandomChooser RandomChooser;

struct _RandomChooser {
    PQueue *q;
    gpointer pool;
    guint size;
};

RandomChooser* random_chooser_init (guint n);
void random_chooser_insert (RandomChooser *rc, gint key, gpointer data);
gpointer random_chooser_get (RandomChooser *rc);
void random_chooser_free (RandomChooser *rc);

#endif // RANDOM_CHOOSER_H
