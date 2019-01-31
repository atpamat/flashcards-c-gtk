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

#ifndef TOPIC_VIEW_H
#define TOPIC_VIEW_H

#include "glib.h"
#include "gtk/gtk.h"

#include "topic_group.h"

G_BEGIN_DECLS

#define TYPE_TOPIC_VIEW                 (topic_view_get_type ())
#define TOPIC_VIEW(obj)               (G_TYPE_CHECK_INSTANCE_CAST ((obj), TYPE_TOPIC_VIEW, TopicView))
#define TOPIC_VIEW_CLASS(klass)        (G_TYPE_CHECK_CLASS_CAST ((klass), TYPE_TOPIC_VIEW, TopicViewClass))
#define IS_TOPIC_VIEW(obj)            (G_TYPE_CHECK_INSTANCE_TYPE ((obj), TYPE_TOPIC_VIEW))
#define IS_TOPIC_VIEW_CLASS(klass)    (G_TYPE_CHECK_CLASS_TYPE ((klass), TYPE_TOPIC_VIEW))
#define TOPIC_VIEW_GET_CLASS(obj)     (G_TYPE_INSTANCE_GET_CLASS ((obj), TYPE_TOPIC_VIEW, TopicViewClass))

typedef struct _TopicView TopicView;
typedef struct _TopicViewClass TopicViewClass;

/**
 * TopicView preview of TopicGroup
 *
 * Signals:
 * "clicked": emitted when user tries to open
 * TopicGroup stored in TopicView
 * "edited": emitted when TopicGroup stored in
 * TopicView is modified
 * "deleted": emitted as a request to delete
 * TopicGroup and destroy this widget
 */
struct _TopicView {
    GtkBox parent_instance;
    
    TopicGroup *group;

    GtkWidget *details;
    GtkWidget *del_button;
    GtkWidget *open_button;
};

struct _TopicViewClass {
    GtkBoxClass parent_class;
};

GType           topic_view_type(void) G_GNUC_CONST;

/**
 * topic_view_new:
 * @tg: TopicGroup object
 * \returns new TopicView object representing @tg
 */
GtkWidget*      topic_view_new        (TopicGroup *tg);

G_END_DECLS

#endif // TOPIC_VIEW_H
