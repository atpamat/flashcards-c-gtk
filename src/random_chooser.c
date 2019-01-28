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

#include "random_chooser.h"

#define POOL_SIZE 5
#define POOL(i) (((PoolElem*)rc->pool)+i)

typedef struct _PoolElem {
    gpointer data;
} PoolElem;

GRand *grand = NULL;

RandomChooser* random_chooser_init (guint n) {
    if (grand == NULL) grand = g_rand_new();
    RandomChooser *rc = g_new (RandomChooser, 1);
    rc->q = queue_init (n);
    rc->size = 0;
    rc->pool = g_new (PoolElem, POOL_SIZE);
}

void random_chooser_insert (RandomChooser *rc, gint key, gpointer data) {
    queue_insert(rc->q, key, data);
}

gpointer random_chooser_get (RandomChooser *rc) {
    while (rc->q->size != 0 && rc->size < POOL_SIZE - 1) {
        POOL(rc->size++)->data = queue_extract_max(rc->q);
    }
    guint rndm = g_rand_int_range (grand, 0, rc->size);
    gpointer value = POOL(rndm)->data;
    POOL(rndm)->data = POOL(--rc->size)->data;
    return value;
}

void random_chooser_free (RandomChooser *rc) {
    g_free (rc->pool);
    queue_free (rc->q);
    g_free (rc);
}
