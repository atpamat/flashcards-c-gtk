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

#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "glib.h"

typedef struct _Pqueue PQueue;

/**
 * PQueue priority queue giving access to elements with
 * biggest keys first
 */
struct _Pqueue {
   guint max_size; 
   guint size;
   gpointer a;
};

/**
 * queue_init:
 * @n: maximal size of the initialized queue
 * \returns new empty priority queue
 */
PQueue* queue_init (guint n);

/**
 * queue_extract_max:
 * @q: a PQueue queue
 * \returns pointer to the element with maximal key in @q
 */
gpointer queue_extract_max (PQueue *q);

/**
 * queue_insert:
 * @q: a PQueue queue
 * @key: key by which @data's priority in @q will be determined
 * @data: data to store in @g
 */
void queue_insert (PQueue *q, gint key, gpointer data);

/**
 * queue_free:
 * @q: queue to be destroyed
 *
 * Doesn't free the memory allocated by objects stored in @q
 * as this memory might still be in use
 */
void queue_free (PQueue *q);

#endif //PRIORITY_QUEUE_H
