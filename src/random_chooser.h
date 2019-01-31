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

/**
 * RandomChooser allows drawing of random object
 * in pool. Object with highest priority are more
 * likely to be drawn first.
 */
struct _RandomChooser {
    PQueue *q;
    gpointer pool;
    guint size;
};

/**
 * random_chooser_init:
 * @n: maximum amount of objects that can be added to the pool
 * \returns RandomChooser object
 */
RandomChooser* random_chooser_init (guint n);

/**
 * random_chooser_insert:
 * @rc: RandomChooser object
 * @key: priority of added object
 * @data: object to add to @rc
 *
 * Adds @data to @rc's object pool with priority @key
 */
void random_chooser_insert (RandomChooser *rc, gint key, gpointer data);

/**
 * random_chooser_get:
 * @rc: RandomChooser object
 * \returns randomly chosen object from @rc and removes it from
 * object pool
 */
gpointer random_chooser_get (RandomChooser *rc);

/**
 * random_chooser_free:
 * @rc: RandomChooser object
 * 
 * frees memory allocated to @rc without freeing object in pool
 */
void random_chooser_free (RandomChooser *rc);

#endif // RANDOM_CHOOSER_H
