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

void file_management_setup();
gboolean get_filepath(GString *filepath, gchar *filename);
gchar* get_filepath_no_check(gchar *filename);
gboolean copy_file(GString *filepath, gchar *src, gchar *dst);
gboolean create_file(GString *filepath, gchar *filename);
void remove_file(gchar *filename);

#endif // FILE_MANAGEMENT_H
