#ifndef VALUE_H
#define VALUE_H

#include "record.h"

void value_to_text(const Record *r, char *text, int size);

void record_print(const Record *r);

int value_set_from_text(Record *r, const char *text);

int value_as_number(const Record *r, double *number);

#endif