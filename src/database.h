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

#ifndef DATABASE_H
#define DATABASE_H

#include "sqlite3.h"
#include "glib.h"

#include "flashcard.h"
#include "topic_group.h"

/**
 * This module provides an interface for working with sqlite3
 * It currently is prone to SQL-injections.
 */

/**
 * database_init:
 * @name: path relative to the application directory in $HOME
 *
 * Creates appropriate tables in database if they don't exist yet.
 */
void database_init(gchar *name);

/**
 * database_open:
 * @name: same as in database_init()
 * \returns sqlite3 connection to database in specified file
 *
 * If the file doesn't exist yet database_open() creates it
 * if possible.
 */
sqlite3* database_open(gchar *name);

/**
 * database_read:
 * \return a GTree object representing all topic groups
 * with flashcards they store
 */
GTree* database_read();

/**
 * database_save:
 * @topic_groups: GTree object to be saved in database
 * \return whether the operation was successful
 *
 * saves groups and flashcards stored in @topic_groups
 * into default database
 */
gboolean database_save(GTree *topic_groups);

#endif // DATABASE_H
