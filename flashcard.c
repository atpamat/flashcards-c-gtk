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

#include "gtk/gtk.h"
#include "glib.h"

#include "flashcard.h"

guint flashcard_new_id();

Flashcard *flashcard_new() {
    Flashcard *flash = g_new(Flashcard, 1);
    flash->id = flashcard_new_id();
    flash->obverse = g_string_new ("");
    flash->reverse = g_string_new ("");
    flash->image = g_string_new ("");
    flash->rimage = g_string_new ("");
    flash->image_flags = 0;
    flash->retention = 20;
    return flash;
}

void flashcard_set_sides(Flashcard *flash, gchar *ob, gchar *rev) {
    g_string_assign(flash->obverse, ob);
    g_string_assign(flash->reverse, rev);
}

void flashcard_set_image(Flashcard *flash, gchar *path) {
    g_string_assign(flash->image, path);
    flash->image_flags |= HAS_FRONT_IMAGE;
}

void flashcard_set_rimage(Flashcard *flash, gchar *path) {
    g_string_assign(flash->rimage, path);
    flash->image_flags |= HAS_REVERSE_IMAGE;
}

void flashcard_remove_image(Flashcard *flash) {
    flash->image_flags &= ~HAS_FRONT_IMAGE;
}

void flashcard_remove_rimage(Flashcard *flash) {
    flash->image_flags &= ~HAS_REVERSE_IMAGE;
}

void flashcard_change_score(Flashcard *flash, gint score_change) {
    flash->retention += score_change;
    if (flash->retention > 100) flash->retention = 100;
    if (flash->retention < -50) flash->retention = -50;
}

guint flashcard_new_id() {
    static guint last_id = 0;
    return ++last_id;
}
