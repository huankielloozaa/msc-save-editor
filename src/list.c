#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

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

void list_print(Node *head)
{
    if (head == NULL) {
        printf("Lista jest pusta:c\n");
        return;
    }
    Node *current = head;
    while (current != NULL) {
        printf("%d. %s (typ : %s, bajtow : %d)\n",
               current->record.id, current->record.name,
               type_name(current->record.type), current->record.data_size);
        current = current->next;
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