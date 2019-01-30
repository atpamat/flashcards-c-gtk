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

#ifndef GROUP_LIST_H
#define GROUP_LIST_H

#include "glib.h"
#include "gtk/gtk.h"

#include "topic_group.h"

G_BEGIN_DECLS

#define TYPE_GROUP_LIST               (group_list_get_type ())
#define GROUP_LIST(obj)               (G_TYPE_CHECK_INSTANCE_CAST ((obj), TYPE_GROUP_LIST, GroupList))
#define GROUP_LIST_CLASS(klass)        (G_TYPE_CHECK_CLASS_CAST ((klass), TYPE_GROUP_LIST, GroupListClass))
#define IS_GROUP_LIST(obj)            (G_TYPE_CHECK_INSTANCE_TYPE ((obj), TYPE_GROUP_LIST))
#define IS_GROUP_LIST_CLASS(klass)    (G_TYPE_CHECK_CLASS_TYPE ((klass), TYPE_GROUP_LIST))
#define GROUP_LIST_GET_CLASS(obj)     (G_TYPE_INSTANCE_GET_CLASS ((obj), TYPE_GROUP_LIST, GroupListClass))

typedef struct _GroupList GroupList;
typedef struct _GroupListClass GroupListClass;

/**
 * GroupList is a widget displaying a list of all stored TopicGroup objects
 * Allows for creation of new TopicGroups
 * 
 * Signals:
 * "quit": emitted when user presses exit button
 * "subwidget_opened": emitted when GroupList creates 
 * a widget that should display over it. Should be preceded
 * by a call to add_new_focused_child_to_queue() from
 * config module (TEMP hack)
 */
struct _GroupList {
    GtkBox parent_instance;
    
    GTree *groups;

    GtkWidget *header_bar;
    GtkWidget *scrollbox;
    GtkWidget *add_butt;
    GtkWidget *exit_butt;
};

struct _GroupListClass {
    GtkBoxClass parent_class;
};

GType           group_list_get_type(void) G_GNUC_CONST;

/**
 * group_list_new:
 * @tree: set of TopicGroup objects to be displayed by
 * this GroupList
 * \returns new GroupList object
 */
GtkWidget*      group_list_new        (GTree     *tree);

G_END_DECLS

#endif // GROUP_LIST_H
