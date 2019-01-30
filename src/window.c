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

#include "window.h"
#include "config.h" // TEMP hack

void widget_stack_remove_child (GtkWidget *child, GtkWidget *stack_w);
void widget_stack_child_opened_subwidget (GtkWidget *child, GtkWidget *stack_w);

enum {
    STACK_EMPTIED,
    LAST_SIGNAL
};

static guint widget_stack_signals[LAST_SIGNAL] = { 0 };

G_DEFINE_TYPE (WidgetStack, widget_stack, GTK_TYPE_STACK)

static void widget_stack_class_init (WidgetStackClass *klass) {
    GObjectClass *gobject_class;
    GtkWidgetClass *widget_class;

    gobject_class = G_OBJECT_CLASS (klass);
    widget_class = (GtkWidgetClass*) klass;

    widget_stack_signals[STACK_EMPTIED] =
        g_signal_new ("emptied",
                      G_OBJECT_CLASS_TYPE (gobject_class),
                      G_SIGNAL_RUN_FIRST | G_SIGNAL_ACTION,
                      0,
                      NULL, NULL,
                      NULL,
                      G_TYPE_NONE, 0);

    gtk_widget_class_set_css_name (widget_class, "widget_stack");
}

static void widget_stack_init (WidgetStack *widget_stack) {
    gtk_widget_set_hexpand (GTK_WIDGET(widget_stack), TRUE);
    gtk_widget_set_vexpand (GTK_WIDGET(widget_stack), TRUE);

    widget_stack->size = 0;
}

GtkWidget* widget_stack_new() {
    GtkWidget *widget = g_object_new (TYPE_WIDGET_STACK, 0);

    return widget;
}

void widget_stack_add_child (WidgetStack *stack, GtkWidget *widget) {
    gchar *tag = g_strdup_printf ("%d", ++stack->size);
    gtk_stack_add_named (GTK_STACK (stack), widget, tag);
    gtk_widget_show (widget);
    gtk_stack_set_visible_child_name (GTK_STACK (stack), tag);
    g_signal_connect (widget, "quit",
        G_CALLBACK(widget_stack_remove_child), stack);
    g_signal_connect (widget, "subwidget_opened",
        G_CALLBACK(widget_stack_child_opened_subwidget), stack);

    g_free (tag);
}

void widget_stack_remove_child (GtkWidget *child, GtkWidget *stack_w) {
    WidgetStack *stack = WIDGET_STACK (stack_w);
    gtk_container_remove (GTK_CONTAINER (stack), child);
    gtk_widget_destroy (child);
    char *tag = g_strdup_printf ("%d", stack->size);
    child = gtk_stack_get_child_by_name(GTK_STACK (stack), tag);
    g_free (tag);
    
    while ((child == NULL || gtk_widget_in_destruction (child))
        && stack->size > 0) {
        tag = g_strdup_printf ("%d", --stack->size);
        child = gtk_stack_get_child_by_name (GTK_STACK (stack), tag);
        g_free (tag);
    }
    if (stack->size == 0) {
        g_signal_emit (stack, widget_stack_signals[STACK_EMPTIED], 0);
        return;
    }
    gtk_stack_set_visible_child (GTK_STACK (stack), child);
}

void widget_stack_child_opened_subwidget (GtkWidget *child, GtkWidget *stack_w){
    WidgetStack *stack = WIDGET_STACK (stack_w);
    GtkWidget *widget = remove_focused_child_from_queue();//TEMP hack
    widget_stack_add_child(stack, widget);
}
