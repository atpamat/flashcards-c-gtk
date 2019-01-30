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

#ifndef FILE_MANAGEMENT_H
#define FILE_MANAGEMENT_H

#include "glib.h"

/**
 * This module provides an interface to file manipulation
 */

/**
 * file_management_setup:
 * Determines the homedirectory of the application,
 * Should be called before using any other functions
 * in this module
 */
void file_management_setup();

/**
 * get_filepath:
 * @filepath: this should be non-NULL GString. It will be set
 * to the full path to the file with name provided in @filename
 * If such file doesn't exist @filepath will remain unchanged
 * @filename: relative path from application directory to the
 * seeked file
 *
 * \return whether *filename exists and if it is a regular file
 */
gboolean get_filepath(GString *filepath, gchar *filename);

/**
 * get_filepath_no_check:
 * @filename: similarly to get_filepath()
 *
 * \return full path to @filename even if the file doesn't exist
 */
gchar* get_filepath_no_check(gchar *filename);

/**
 * copy_file:
 * @filepath: same as in get_filepath()
 * @src: full path to file which should be copied
 * @dst: path relative to app directory
 */
gboolean copy_file(GString *filepath, gchar *src, gchar *dst);

/**
 * @filepath: same as in get_filepath()
 * @filename: name of the file to create in app dir
 * \return 0 if file was created. Something else if it
 * already existed or otherwise
 * 
 * Attempts to create @filename in app dir
 */
gboolean create_file(GString *filepath, gchar *filename);

/**
 * remove_file:
 * @filename: name of the file in app dir to be
 * removed from filesystem
 */
void remove_file(gchar *filename);

#endif // FILE_MANAGEMENT_H
