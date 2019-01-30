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

#ifndef FLASHCARD_H
#define FLASHCARD_H

#define HAS_FRONT_IMAGE 0x1
#define HAS_REVERSE_IMAGE 0x2

#include "gtk/gtk.h"
#include "glib.h" //GString

typedef struct _Flashcard Flashcard;

/**
 * Flashcard stores details describing the flashcard
 */
struct _Flashcard {
    guint id;
    gint retention;
    guint image_flags;
    GString *obverse, *reverse;
    GString *image, *rimage; // not really GtkImage
};

/**
 * flashcard_new:
 * \return new Flashcard object
 */
Flashcard *flashcard_new(void);

/**
 * flashcard_new_with_id:
 * @id: id to assign to the flashcard
 *
 * creates Flashcard object with specific id
 */
Flashcard *flashcard_new_with_id(guint id);

/**
 * flashcard_set_sides:
 * @flash: flashcard to be edited
 * @ob: text to be inserted into obverse side of flashcard
 * @rev: text to be stored in reverse side of flashcard
 */
void flashcard_set_sides(Flashcard *flash, const gchar *ob, const gchar *rev);

/**
 * flashcard_set_image:
 * @flash: same as in flashcard_set_sides()
 * @path: path to the image to be placed on obverse side of flashcard
 */
void flashcard_set_image(Flashcard *flash, const gchar *path);

/**
 * flashcard_remove_image:
 * @flash: same as in flashcard_set_image()
 *
 * removes image from obverse side of flashcard
 */
void flashcard_remove_image(Flashcard *flash);

/**
 * flashcard_set_rimage:
 * Analogical to flashcard_set_image() but for reverse side
 */
void flashcard_set_rimage(Flashcard *flash, const gchar *path);

/**
 * flashcard_remove_rimage:
 * Analogical to flashcard_remove_image() for reverse side
 */
void flashcard_remove_rimage(Flashcard *flash);

/**
 * flashcard_change_score:
 * @flash: same as in flashcard_set_sides()
 * @score_change: points to be added to retention level
 */
void flashcard_change_score(Flashcard *flash, gint score_change);

/**
 * flashcard_set_score:
 * Analogical to flashcard_change_score() but sets fixed @score
 */
void flashcard_set_score(Flashcard *flash, gint score);

#endif //FLASHCARD_H
