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

#include "external_data.h"
#include "file_management.h"
#include "flashcard.h"


GString* read_lines(GDataInputStream *stream, gint lines) {
    GString *str = g_string_new ("");
    if (lines <= 0) return str;
    GError *err = NULL;
    gint len;
    gchar *input = g_data_input_stream_read_line_utf8(stream, &len, NULL, &err);
    if (err != NULL) goto error;
    g_string_append (str, input);
    while (--lines > 0) {
        g_free(input);
        g_string_append_unichar (str, u'\n');
        input = g_data_input_stream_read_line_utf8(stream, &len, NULL, &err);
        if (err != NULL) goto error;
        g_string_append (str, input);
    }
    g_print("test: %s\n", str->str);
    return str;
    //g_free(in);
    error: ;
    g_print(err->message);
    g_error_free (err);
    return str;
}

gint read_int(GDataInputStream *stream) {
    gint len;
    GError *err = NULL;
    gchar *str = g_data_input_stream_read_line_utf8(stream, &len, NULL, &err);
    gint success, count = 0;
    if (err != NULL) goto error;
    success = g_ascii_string_to_unsigned (str, 10, 0, 10, &count, &err);
    if (err != NULL) count = 0;

    error: ;
    if (err != NULL) {
        g_print (err->message);
        g_error_free (err);
    }
    return count;
}

void import_from_file(gchar *filepath, TopicGroup *tg) {
    GError *err = NULL;
    GFile *f = g_file_new_for_path(filepath);
    GFileInputStream *fi = g_file_read(f, NULL, &err);
    if (err != NULL) goto error;
    GDataInputStream *data = g_data_input_stream_new(fi);
    if (err != NULL) goto clean;
    gint count = read_int(data);

    for (int i = 0; i < count; ++i) {
        gint lines, rlines;
        lines = read_int(data);
        rlines = read_int(data);
        g_print("fejif %d %d\n", lines, rlines);
        GString *obverse = read_lines(data, lines);
        GString *reverse = read_lines(data, rlines);
        Flashcard *flash = flashcard_new();
        flashcard_set_sides(flash, obverse->str, reverse->str);
        topic_group_add_flashcard(tg, flash);
        g_string_free(obverse, TRUE);
        g_string_free(reverse, TRUE);
    }
g_print("%d", count);
    clean: ;
    g_object_unref(data);
    g_object_unref(fi);
    g_object_unref(f);
    error: ;
    if (err == NULL) return;
    g_print(err->message);
    g_error_free (err);
}
