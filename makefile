CC=gcc
BINDIR=bin
SRCDIR=src
RELEASEFLAGS= #-Wall -Wextra -Werror
CFLAGS= -std=c11 $(RELEASEFLAGS) $(shell pkg-config --cflags gtk+-3.0) -I$(BINDIR)
#CFLAGS= -std=c11 -Wall -Wextra -Werror $(shell pkg-config --cflags gtk+-3.0) -I$(BINDIR)

LDLIBS = $(shell pkg-config --libs gtk+-3.0)
LDFLAGS= -lm -lsqlite3

DEPS = flashcard.h flashcard_widget.h window.h topic_group.h quiz.h\
       flashcard_edit.h group_widget.h topic_view.h group_list.h \
       config.h file_management.h database.h \
       priority_queue.h random_chooser.h external_data.h
DEPS = $(patsubst %,$(SRCDIR)/%,$(_DEPS))

_OBJ = flashcard.o flashcard_widget.o window.o topic_group.o quiz.o\
        flashcard_edit.o group_widget.o topic_view.o group_list.o \
        config.o file_management.o database.o \
        priority_queue.o random_chooser.o external_data.o main.o
OBJ = $(patsubst %,$(BINDIR)/%,$(_OBJ))

$(BINDIR)/flashcards: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS) $(LDLIBS) $(LDFLAGS)

$(BINDIR)/%.o: $(SRCDIR)/%.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS) $(LDLIBS)

.PHONY: clean

clean:
	rm -f $(BINDIR)/*.o
