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

#ifndef EXTERNAL_DATA_H
#define EXTERNAL_DATA_H

#include "glib.h"

#include "topic_group.h"

/**
 * import_from_file:
 * @filename: textfile describing flashcards
 * @tg: TopicGroup to which flashcards should be added
 *
 * File contents should adhere to following rules:
 * first line contains single number between 0-10
 * which is the number of flashcards that will follow
 * respective groups of lines start with two numbers
 * (on separate lines) which specify the amount of
 * lines that obverse and reverse of the flashcard take
 */
void import_from_file(gchar *filename, TopicGroup *tg);

#endif //EXTERNAL_DATA_H
