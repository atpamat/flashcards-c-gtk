CC=gcc
BINDIR=bin
RELEASEFLAGS= #-Wall -Wextra -Werror
CFLAGS= -std=c11 $(RELEASEFLAGS) $(shell pkg-config --cflags gtk+-3.0) -I$(BINDIR)
#CFLAGS= -std=c11 -Wall -Wextra -Werror $(shell pkg-config --cflags gtk+-3.0) -I$(BINDIR)

LDLIBS = $(shell pkg-config --libs gtk+-3.0)
LDFLAGS= -lm

DEPS = flashcard.h flashcard_widget.h window.h topic_group.h quiz.h\
       priority_queue.h random_chooser.h image_loader.h dir_chooser.h
#DEPS = $(patsubst %,$(BINDIR)/%,$(_DEPS))

_OBJ = flashcard.o flashcard_widget.o window.o topic_group.o quiz.o\
        priority_queue.o random_chooser.o main.o
OBJ = $(patsubst %,$(BINDIR)/%,$(_OBJ))

$(BINDIR)/flashcards: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS) $(LDLIBS) $(LDFLAGS)

$(BINDIR)/%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS) $(LDLIBS)

.PHONY: clean

clean:
	rm -f $(BINDIR)/*.o
