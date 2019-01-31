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

#include "priority_queue.h"

#define A_PRIO(i) heap_elem(q, i)->priority
#define A_DATA(i) heap_elem(q, i)->data

/**
 * HeapElem allows storing new elements in max heap
 */
typedef struct _HeapElem {
    gpointer data;
    gint priority;
} HeapElem;

guint heap_parent(guint i);
guint heap_left(guint i);
guint heap_right(guint i);
HeapElem* heap_elem(PQueue *q, guint i);
void max_heapify(PQueue *q, guint i);
void heap_swap(PQueue *q, guint a, guint b);

PQueue* queue_init (guint n) {
    PQueue *q = g_new(PQueue, 1);
    q->max_size = n;
    q->size = 0;
    q->a = g_new(HeapElem, n+1);

    return q;
}

gpointer queue_extract_max (PQueue *q) {
    if (q->size < 1) return NULL;
    gpointer max = A_DATA(1);
    A_DATA(1) = A_DATA(q->size);
    A_PRIO(1) = A_PRIO(q->size);
    q->size--;
    max_heapify(q, 1);
    return max;
}

void queue_insert (PQueue *q, gint key, gpointer data) {
    if (q->size == q->max_size) return;
    (q->size)++;
    guint i = q->size;
    A_DATA(i) = data;
    A_PRIO(i) = key;

    while (i > 1 && A_PRIO(heap_parent(i)) < A_PRIO(i)) {
        heap_swap(q, heap_parent(i), i);
        i = heap_parent(i);
    }
}

void queue_free (PQueue *q) {
    g_free (q->a);
    g_free (q);
}

guint heap_parent(guint i) {
    return i/2;
}

guint heap_left(guint i) {
    return i*2;
}

guint heap_right(guint i) {
    return i*2 + 1;
}

HeapElem* heap_elem(PQueue *q, guint i) {
    HeapElem *he = q->a;
    return he+i;
}

void max_heapify(PQueue *q, guint i) {
    guint l = heap_left(i);
    guint r = heap_right(i);
    guint largest = i;

    if (l <= q->size && A_PRIO(l) > A_PRIO(i))
        largest = l;
    if (r <= q->size && A_PRIO(r) > A_PRIO(largest))
        largest = r;

    if (largest != i) {
        heap_swap(q, i, largest);
        max_heapify(q, largest);
    }
}

void heap_swap(PQueue *q, guint a, guint b) {
    gpointer tdata = A_DATA(a);
    guint tkey = A_PRIO(a);
    A_DATA(a) = A_DATA(b);
    A_PRIO(a) = A_PRIO(b);
    A_DATA(b) = tdata;
    A_PRIO(b) = tkey;
}
