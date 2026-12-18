#ifndef LIST_H
#define LIST_H

#include "record.h"


int list_add_end(Node **head, int id, const char *name, const unsigned char *data, int size);


Node *list_find_by_id(Node *head, int id);


Node *list_find_by_name(Node *head, const char *name);


int list_remove_by_id(Node **head, int id);


int list_count(Node *head);


void list_print(Node *head, int limit);


void list_free(Node **head);

int list_add_new(Node **head, const char *name, ValueType type, const char *text);

int list_count_by_prefix(Node *head, const char *prefix);


int list_remove_by_prefix(Node **head, const char *prefix);


int list_filter_by_name(Node *head, const char *part, Node **result);
int list_filter_by_type(Node *head, ValueType type, Node **result);
int list_filter_by_range(Node *head, double min, double max, Node **result);

#endif