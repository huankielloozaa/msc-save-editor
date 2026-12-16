#ifndef SAVE_IO_H
#define SAVE_IO_H

#include "record.h"

int load_save(const char *path, Node **head);
int save_to_file(const char *path, Node *head);

#endif