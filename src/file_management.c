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
#include "gio/gio.h"

gchar *home_dir;
gboolean home_dir_exists = FALSE;
//gchar *tmp_dir;

void file_management_setup() {
    home_dir = g_strconcat(g_get_home_dir(), "/.flashcardsi308/", NULL);
    home_dir_exists = g_file_test (home_dir, G_FILE_TEST_IS_DIR);
    if (!home_dir_exists) {
        g_mkdir(home_dir, 0700);
        home_dir_exists = g_file_test (home_dir, G_FILE_TEST_IS_DIR);
    }
    //GError *error;
    //tmp_dir = g_dir_make_tmp (NULL, &error);
}

gboolean get_filepath(GString *filepath, gchar *filename) {
    if (!home_dir_exists) return FALSE;
    g_string_assign (filepath, home_dir);
    g_string_append (filepath, filename);
    return g_file_test (filepath->str, G_FILE_TEST_IS_REGULAR);
}

gchar* get_filepath_no_check(gchar *filename) {
    return g_strdup_printf("%s%s", home_dir, filename);
}

gboolean copy_file(GString *filepath, gchar *src, gchar *dst) {
    get_filepath(filepath, dst);
    GFile *src_f = g_file_new_for_path(src);
    GFile *dst_f = g_file_new_for_path(filepath->str);
    gboolean result;
    if (g_file_equal(src_f, dst_f)) {
        result = FALSE;
        goto copy_file_clean;
    }
    g_print("copying %s %s\n", src, filepath->str);
    if (g_file_test (filepath->str, G_FILE_TEST_EXISTS)) {
        if (g_unlink(filepath->str) != 0) return FALSE;
    }

    GError *err = NULL;
    result = g_file_copy(src_f, dst_f, G_FILE_COPY_NONE, NULL, NULL,
        NULL, &err);
    if (err != NULL) {
        g_print(err->message);
        g_error_free (err);
    }
    copy_file_clean: ;
    g_object_unref (src_f);
    g_object_unref (dst_f);
    return result;
}

gboolean create_file(GString *filepath, gchar *filename) {
    if (get_filepath(filepath, filename)) return 1; //file already exists
    gboolean status = 0;
    GFile *f = g_file_new_for_path(filepath->str);
    GError *err = NULL;

    GFileOutputStream *file = g_file_create (f, G_FILE_CREATE_PRIVATE,
        NULL, &err);
    if (err != NULL) {
        g_print (err->message);
        g_error_free (err);
        status = 1;
        goto create_file_clean;
    }
    g_object_unref (file);
    
    create_file_clean:
    g_object_unref (f);
    return status; // @TODO create file
}

void remove_file(gchar *filename) {
    gchar *filepath = get_filepath_no_check(filename);    
    if (g_file_test(filepath, G_FILE_TEST_IS_REGULAR)) {
        g_unlink(filepath);
    }
}
