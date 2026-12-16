#ifndef LIST_H
#define LIST_H

#include "record.h"


int list_add_end(Node **head, int id, const char *name, const unsigned char *data, int size);


Node *list_find_by_id(Node *head, int id);


Node *list_find_by_name(Node *head, const char *name);


int list_remove_by_id(Node **head, int id);


int list_count(Node *head);


void list_print(Node *head);


void list_free(Node **head);

#endif