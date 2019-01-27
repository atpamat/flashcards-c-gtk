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

#include "glib.h"
#include "stdlib.h"

#ifndef WINDOWS

#include "sys/stat.h"
#include "sys/types.h"

struct stat st = {0};

gboolean get_homedir(GString *home_dir) {
    gchar *homedir = getenv("HOME");
    if (homedir == NULL) return FALSE;
    if (home_dir == NULL) return FALSE;
    g_string_erase(home_dir, 0, -1);
    g_string_append(home_dir, homedir);
    g_string_append(home_dir, "/.flashcardsi308");
    if (stat(home_dir->str, &st) == -1) {
        mkdir(home_dir->str, 0700);
    }
    if (stat(home_dir->str, &st) == -1) {
        g_string_free (home_dir, TRUE);
        return FALSE;
    }
    g_string_append(home_dir, "/");
    return TRUE;
}

#else

gboolean get_homedir(GString *home_dir) {
    return FALSE;
}

#endif
