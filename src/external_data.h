#ifndef EXTERNAL_DATA_H
#define EXTERNAL_DATA_H

#include "glib.h"

#include "topic_group.h"

void import_from_file(gchar *filename, TopicGroup *tg);

#endif //EXTERNAL_DATA_H
