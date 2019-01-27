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

#include "dir_chooser.h"

gboolean get_filepath(GString *filepath, gchar *filename) {
    if (get_homedir(filepath) == FALSE) return FALSE;
    // @TODO check if temp file exists
    g_string_append(filepath, filename);
    return TRUE;
}
