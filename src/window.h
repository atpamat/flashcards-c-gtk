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

#ifndef WINDOW_H
#define WINDOW_H

#include "gtk/gtk.h"
#include "glib.h"

G_BEGIN_DECLS

#define TYPE_WIDGET_STACK               (widget_stack_get_type ())
#define WIDGET_STACK(obj)               (G_TYPE_CHECK_INSTANCE_CAST ((obj), TYPE_WIDGET_STACK, WidgetStack))
#define WIDGET_STACK_CLASS(klass)       (G_TYPE_CHECK_CLASS_CAST ((klass), TYPE_WIDGET_STACK, WidgetStackClass))
#define IS_WIDGET_STACK(obj)            (G_TYPE_CHECK_INSTANCE_TYPE ((obj), TYPE_WIDGET_STACK))
#define IS_WIDTGET_STACK_CLASS(klass)   (G_TYPE_CHECK_CLASS_TYPE ((klass), TYPE_WIDGET_STACK))
#define WIDGET_STACK_GET_CLASS(obj)     (G_TYPE_INSTANCE_GET_CLASS ((obj), TYPE_WIDGET_STACK, WidgetStackClass))

typedef struct _WidgetStack WidgetStack;
typedef struct _WidgetStackClass WidgetStackClass;

struct _WidgetStack {
    GtkStack parent_instance;
    guint size;
};

struct _WidgetStackClass {
    GtkStackClass parent_class;
};

GtkWidget* widget_stack_new();
void widget_stack_add_child(WidgetStack *stack, GtkWidget *widget);

G_END_DECLS

#endif //WINDOW_H
