#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include "value.h"

int list_add_end(Node **head, int id, const char *name, const unsigned char *data, int size)
{
    
    if (list_find_by_id(*head, id) != NULL) {
        return 0;
    }
    if (name != NULL && list_find_by_name(*head, name) != NULL) {
        return 0;
    }

    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return 0;
    }
    if (record_fill(&node->record, id, name, data, size) == 0) {
        free(node);
        return 0;
    }
    node->next = NULL;

    if (*head == NULL) {
        *head = node;
    } else {
        Node *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = node;
    }
    return 1;
}

Node *list_find_by_id(Node *head, int id)
{
    Node *current = head;
    while (current != NULL) {
        if (current->record.id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

Node *list_find_by_name(Node *head, const char *name)
{
    Node *current = head;
    while (current != NULL) {
        if (strcmp(current->record.name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int list_remove_by_id(Node **head, int id)
{
    Node *current = *head;
    Node *previous = NULL;

    while (current != NULL) {
        if (current->record.id == id) {
            if (previous == NULL) {
                *head = current->next;      
            } else {
                previous->next = current->next;
            }
            record_clear(&current->record);
            free(current);
            return 1;
        }
        previous = current;
        current = current->next;
    }
    return 0;
}

int list_count(Node *head)
{
    int count = 0;
    Node *current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void list_print(Node *head, int limit)
{
    if (head == NULL) {
        printf("Lista jest pusta.\n");
        return;
    }
    int shown = 0;
    Node *current = head;
    while (current != NULL && (limit <= 0 || shown < limit)) {
        record_print(&current->record);
        current = current->next;
        shown++;
    }
}

void list_free(Node **head)
{
    Node *current = *head;
    while (current != NULL) {
        Node *next = current->next;
        record_clear(&current->record);
        free(current);
        current = next;
    }
    *head = NULL;
}



static int next_id(Node *head)
{
    int max = 0;
    Node *current = head;
    while (current != NULL) {
        if (current->record.id > max) {
            max = current->record.id;
        }
        current = current->next;
    }
    return max + 1;
}

int list_add_new(Node **head, const char *name, ValueType type, const char *text)
{
    const unsigned char *tag = type_tag(type);
    if (tag == NULL || name == NULL || text == NULL) {
        return 0;
    }
    for (int i = 0; name[i] != '\0'; i++) {
        if (name[i] < 32 || name[i] > 126) {
            return 0;               
        }
    }

    
    unsigned char start[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    for (int i = 0; i < 5; i++) {
        start[i] = tag[i];
    }
    int size = 6;                  
    if (type == TYPE_INT || type == TYPE_FLOAT) {
        size = 9;                  
    }

   
    Record temp;
    if (record_fill(&temp, 1, name, start, size) == 0) {
        return 0;
    }
    if (value_set_from_text(&temp, text) == 0) {
        record_clear(&temp);
        return 0;
    }

    int ok = list_add_end(head, next_id(*head), name, temp.data, temp.data_size);
    record_clear(&temp);
    return ok;
}


static int starts_with(const char *text, const char *prefix)
{
    int i = 0;
    while (prefix[i] != '\0') {
        if (text[i] != prefix[i]) {
            return 0;
        }
        i++;
    }
    return 1;
}

int list_count_by_prefix(Node *head, const char *prefix)
{
    int count = 0;
    Node *current = head;
    while (current != NULL) {
        if (starts_with(current->record.name, prefix)) {
            count++;
        }
        current = current->next;
    }
    return count;
}

int list_remove_by_prefix(Node **head, const char *prefix)
{
    if (prefix[0] == '\0') {
        return 0;                   
    }

    int removed = 0;
    Node *current = *head;
    Node *previous = NULL;
    while (current != NULL) {
        Node *next = current->next;
        if (starts_with(current->record.name, prefix)) {
            if (previous == NULL) {
                *head = next;
            } else {
                previous->next = next;
            }
            record_clear(&current->record);
            free(current);
            removed++;
        } else {
            previous = current;
        }
        current = next;
    }
    return removed;
}

static int add_copy(Node **result, const Record *r)
{
    return list_add_end(result, r->id, r->name, r->data, r->data_size);
}

int list_filter_by_name(Node *head, const char *part, Node **result)
{
    *result = NULL;
    Node *current = head;
    while (current != NULL) {
        if (strstr(current->record.name, part) != NULL) {
            if (add_copy(result, &current->record) == 0) {
                list_free(result);
                return 0;
            }
        }
        current = current->next;
    }
    return 1;
}

int list_filter_by_type(Node *head, ValueType type, Node **result)
{
    *result = NULL;
    Node *current = head;
    while (current != NULL) {
        if (current->record.type == type) {
            if (add_copy(result, &current->record) == 0) {
                list_free(result);
                return 0;
            }
        }
        current = current->next;
    }
    return 1;
}

int list_filter_by_range(Node *head, double min, double max, Node **result)
{
    *result = NULL;
    Node *current = head;
    while (current != NULL) {
        double number;
        if (value_as_number(&current->record, &number) == 1 && number >= min && number <= max) {
            if (add_copy(result, &current->record) == 0) {
                list_free(result);
                return 0;
            }
        }
        current = current->next;
    }
    return 1;
}