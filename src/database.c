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

#include "database.h"
#include "file_management.h"
#include "config.h"
#include "topic_group.h"
#include "flashcard.h"

gint tree_compare(gconstpointer a, gconstpointer b);

typedef struct _RelationEntry {
    guint group;
    guint flash;
} RelationEntry;

void database_init(gchar *name) {
    sqlite3 *db = database_open(name);
    if (db == NULL) return;
    sqlite3_stmt *stmt;
    sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS topic_groups\
        (id INTEGER, name TEXT, description TEXT)", -1, &stmt, NULL);
    sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS flashcards\
        (id INTEGER, obverse TEXT, reverse TEXT, retention INT,\
         imageflags INT, image TEXT, rimage TEXT)", -1, &stmt, NULL);
    sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS relation\
        (group_id INT, flash_id)",
         -1, &stmt, NULL);
    sqlite3_close (db);
}

sqlite3* database_open(gchar *name) {
    gchar *filepath = get_filepath_no_check(name);
    // open connection to a DB
    sqlite3 *db;
    if (SQLITE_OK != sqlite3_open_v2(filepath, &db,
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, NULL)) {
        g_print ("Failed to open database %s\n", filepath);
        sqlite3_close(db);
    }

    /*
    GString *filepath = g_string_new ("");
    if (get_filepath(filepath, name)) {
        goto open_db; 
    }

    if (create_file(filepath, name)) {
        g_string_free (filepath, TRUE);
        return NULL;
    }
    open_db:;
    sqlite3 *db;
    sqlite3_open(filepath->str, &db);
    if (db == NULL) {
        g_string_free (filepath, TRUE);
        return NULL;
    }
    */
    
    //g_string_free (filepath, FALSE);

    return db;
}

GTree* database_read() {
    sqlite3 *db = database_open("database.db");
    if (db == NULL) return NULL;
    sqlite3_stmt *stmt;

    GTree *topic_groups = g_tree_new(&tree_compare);
    sqlite3_prepare_v2(db, "SELECT id, name, description FROM topic_groups",
        -1, &stmt, NULL);
    guint max_id = 0;
    if (sqlite3_step(stmt) != SQLITE_ROW) return topic_groups;
    while (sqlite3_step(stmt) != SQLITE_DONE) {
    g_print ("here\n");
        guint id = sqlite3_column_int(stmt, 0);
        if (id > max_id) max_id = id;
        TopicGroup *tg = topic_group_new_with_id(id);

        topic_group_set_name(tg, sqlite3_column_text(stmt, 1));
        topic_group_set_description(tg, sqlite3_column_text(stmt, 2));
        g_tree_insert (topic_groups, &(tg->id), tg);
    }
    set_last_group(max_id);
    sqlite3_finalize(stmt);

    GTree *rel = g_tree_new(&tree_compare);
    sqlite3_prepare_v2(db, "SELECT group_id, flash_id FROM relation",
        -1, &stmt, NULL);
    while (sqlite3_step(stmt) != SQLITE_DONE) {
        guint id = sqlite3_column_int(stmt, 0);
        gpointer group = g_tree_lookup (topic_groups, &id);
        if (group == NULL) continue;
        guint *id_key = g_new(guint, 1);
        *id_key = sqlite3_column_int(stmt, 1);
        g_tree_insert (rel, id_key, group);
    }
    sqlite3_finalize(stmt);

    max_id = 0;
    sqlite3_prepare_v2(db, "SELECT id, obverse, reverse, retention,\
        imageflags, image, rimage FROM flashcards", -1, &stmt, NULL);
    while (sqlite3_step(stmt) != SQLITE_DONE) {
        guint id = sqlite3_column_int(stmt, 0);
        if (id > max_id) max_id = id;
        Flashcard *f = flashcard_new_with_id(id);
        flashcard_set_sides(f, sqlite3_column_text(stmt, 1),
            sqlite3_column_text(stmt, 2));
        flashcard_set_score(f, sqlite3_column_int(stmt, 3));
        f->image_flags = sqlite3_column_int(stmt, 4);
        flashcard_set_image(f, sqlite3_column_text(stmt, 5));
        flashcard_set_rimage(f, sqlite3_column_text(stmt, 6));
        
        id = f->id;
        TopicGroup *tg = g_tree_lookup(rel, &id);
        if (tg == NULL) {
            g_free (f);
            continue;
        }
        topic_group_add_flashcard(tg, f);
    }
    set_last_flash(max_id);
    sqlite3_finalize(stmt);

    sqlite3_close (db);
    return topic_groups;
}

typedef struct _group_db {
    TopicGroup *tg;
    sqlite3 *db;
}group_db;

void flashcard_traverse(Flashcard *f, void *data) {
    group_db *real_data = (group_db*) data;
    TopicGroup *tg = real_data->tg;
    sqlite3 *db = real_data->db;
    sqlite3_stmt *stmt;
    g_print ("flashcard %d\n", f->id);
    sqlite3_exec(db, g_strdup_printf("INSERT INTO flashcards\
        (id, obverse, reverse, retention, imageflags, image, rimage)\
        VALUES (%d, %s, %s, %d, %d, %s, %s)", f->id, f->obverse->str,
            f->reverse->str, f->retention, f->image_flags, f->image->str,
            f->rimage->str), -1, &stmt, NULL);

    sqlite3_exec(db, g_strdup_printf("INSERT INTO relation\
        (group_id, flash_id) VALUES (%d, %d)",
        tg->id, f->id), -1, &stmt, NULL);
}

gboolean traverse_groups(gpointer key, gpointer value, gpointer data) {
    sqlite3 *db = (sqlite3*)data;
    TopicGroup *tg = value;    
    sqlite3_stmt *stmt;
    sqlite3_exec(db, g_strdup_printf("INSERT INTO topic_groups\
        (id, name, description) VALUES (%d, %s, %s)",
        tg->id, tg->name, tg->desc), -1, &stmt, NULL);
    group_db gd = {tg, db};
    for_flashcard_in_topic_group(tg, &flashcard_traverse, &gd);
    return FALSE;
}

gboolean database_save(GTree *topic_groups) {
    database_init("tmp.db");
    sqlite3 *db = database_open("tmp.db");
    if (db == NULL) return FALSE;
    g_tree_foreach(topic_groups, &traverse_groups, db);    
    sqlite3_close (db);

    GString *filepath = g_string_new ("");
    copy_file(filepath, get_filepath_no_check("tmp.db"), "database.db");
    remove_file("tmp.db");
}

gint tree_compare(gconstpointer a, gconstpointer b) {
    gint *av = (gint*)a;
    gint *bv = (gint*)b;
    return *bv-*av;
}
