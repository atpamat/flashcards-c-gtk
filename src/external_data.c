#include "external_data.h"
#include "file_management.h"
#include "flashcard.h"

#define READ_LINE(stream) g_data_input_stream_read_line_utf8(stream, &len, NULL, &err)

GString* read_lines(GDataInputStream *stream, guint lines) {
    GString *str = g_string_new ("");
    GError *err = NULL;
    gint len;
    gchar *in = READ_LINE(stream);
    if (err != NULL) goto error;
    g_string_append (str, in);
    for (int i = 0; i < lines; ++i) {
        g_free(in);
        g_string_append_c (str, '\n');
        in = READ_LINE(stream);
        if (err != NULL) goto error;
        g_string_append (str, in);
    }
    g_free(in);
    error: ;
    g_print(err->message);
    g_error_free (err);
    return str;
}

void import_from_file(gchar *filepath, TopicGroup *tg) {
    GError *err = NULL;
    GFile *f = g_file_new_for_path(filepath);
    GFileInputStream *fi = g_file_read(f, NULL, &err);
    if (err != NULL) goto error;
    GDataInputStream *data = g_data_input_stream_new(fi);
    guint count = g_data_input_stream_read_uint32 (data, NULL, &err);
    if (err != NULL) goto error;

    /*
    for (int i = 0; i < count; ++i) {
        guint lines, rlines;
        lines = g_data_input_stream_read_uint32 (data, NULL, &err);
        if (err != NULL) goto error;
        rlines = g_data_input_stream_read_uint32 (data, NULL, &err);
        if (err != NULL) goto error;
        GString *obverse = read_lines(data, lines);
        GString *reverse = read_lines(data, rlines);
        Flashcard *flash = flashcard_new();
        flashcard_set_sides(flash, obverse->str, reverse->str);
        topic_group_add_flashcard(tg, flash);
        g_string_free(obverse, TRUE);
        g_string_free(reverse, TRUE);
    }
*/
    g_print("test");
g_print("%d", count);
    g_object_unref(fi);
    g_object_unref(f);
    error: ;
    g_print(err->message);
    g_error_free (err);
}
