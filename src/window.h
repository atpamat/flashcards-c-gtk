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
#define IS_WIDGET_STACK_CLASS(klass)    (G_TYPE_CHECK_CLASS_TYPE ((klass), TYPE_WIDGET_STACK))
#define WIDGET_STACK_GET_CLASS(obj)     (G_TYPE_INSTANCE_GET_CLASS ((obj), TYPE_WIDGET_STACK, WidgetStackClass))

typedef struct _WidgetStack WidgetStack;
typedef struct _WidgetStackClass WidgetStackClass;

/**
 * WidgetStack provides an easy way for full-window widgets
 * to create full-window children. Closing child widget
 * automatically reopens the parent widget.
 *
 * Signals:
 * "emptied" - is emitted when last widget has been removed
 * from the stack
 */
struct _WidgetStack {
    GtkStack parent_instance;
    guint size;
};

struct _WidgetStackClass {
    GtkStackClass parent_class;
};

/**
 * widget_stack_new:
 * Creates a new WidgetStack.
 *
 * \return new WidgetStack
 */
GtkWidget* widget_stack_new();

/**
 * widget_stack_add_child:
 * @stack: WidgetStack to which @widget will be added
 * @widget: a GtkWidget. In order to remove it from stack it must
 * send 'quit' signal. In order to push new widgets to the stack
 * it requires 'subwidget_added' signal.
 *
 * Causes @widget to take over the whole viewport of @stack until
 * it emits 'quit' signal
 */
void widget_stack_add_child(WidgetStack *stack, GtkWidget *widget);

G_END_DECLS

#endif //WINDOW_H
