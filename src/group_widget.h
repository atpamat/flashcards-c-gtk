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

#ifndef GROUP_WIDGET_H
#define GROUP_WIDGET_H

#include "glib.h"
#include "gtk/gtk.h"

#include "topic_group.h"

G_BEGIN_DECLS

#define TYPE_GROUP_WIDGET               (group_widget_get_type ())
#define GROUP_WIDGET(obj)               (G_TYPE_CHECK_INSTANCE_CAST ((obj), TYPE_GROUP_WIDGET, GroupWidget))
#define GROUP_WIDGET_CLASS(klass)        (G_TYPE_CHECK_CLASS_CAST ((klass), TYPE_GROUP_WIDGET, GroupWidgetClass))
#define IS_GROUP_WIDGET(obj)            (G_TYPE_CHECK_INSTANCE_TYPE ((obj), TYPE_GROUP_WIDGET))
#define IS_GROUP_WIDGET_CLASS(klass)    (G_TYPE_CHECK_CLASS_TYPE ((klass), TYPE_GROUP_WIDGET))
#define GROUP_WIDGET_GET_CLASS(obj)     (G_TYPE_INSTANCE_GET_CLASS ((obj), TYPE_GROUP_WIDGET, GroupWidgetClass))

/**
 * GroupWidget displays list of flashcards belonging
 * to single TopicGroup. Allows managing the flashcards
 * along with adding them in bulk from file.
 * Provides a way to start Quizes
 *
 * Signals:
 * "quit": emitted as a request for parent widget to
 * destroy this widget and display in its place
 * "subwidget_opened": emitted when GroupWidget creates
 * a subwidget which takes whole area occupied by this
 * widget
 */
typedef struct _GroupWidget GroupWidget;
typedef struct _GroupWidgetClass GroupWidgetClass;

struct _GroupWidget {
    GtkBox parent_instance;
    
    TopicGroup *topic_group;

    GtkWidget *header_bar;
    GtkWidget *scrollbox;
    GtkWidget *add_butt;
    GtkWidget *ext_butt;
    GtkWidget *quiz_butt;
    GtkWidget *exit_butt;
};

struct _GroupWidgetClass {
    GtkBoxClass parent_class;
};

GType           group_widget_get_type(void) G_GNUC_CONST;

/**
 * group_widget_new:
 * @tg: TopicGroup object from which GroupWidget should be created
 * \returns GroupWidget object displaying flashcards from @tg
 */
GtkWidget*      group_widget_new        (TopicGroup     *tg);

/**
 * group_widget_set:
 * @gw: GroupWidget to apply changes to
 * @tg: TopicGroup to be displayed by @gw
 *
 * adds all flashcards from @tg to @gw
 */
void            group_widget_set (GroupWidget *gw, TopicGroup *tg);

G_END_DECLS

#endif // GROUP_WIDGET_H
