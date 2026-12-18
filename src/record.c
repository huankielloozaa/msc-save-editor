#include <stdlib.h>
#include <string.h>
#include "record.h"


static const unsigned char TAG_BOOL[5]   = {0xFF, 0x9C, 0x7C, 0x4D, 0xAD};
static const unsigned char TAG_INT[5]    = {0xFF, 0x56, 0x08, 0xA8, 0xE2};
static const unsigned char TAG_FLOAT[5]  = {0xFF, 0x6B, 0xD7, 0x3E, 0x6E};
static const unsigned char TAG_STRING[5] = {0xFF, 0xEE, 0xF1, 0xE9, 0xFD};


static int has_tag(const unsigned char *data, const unsigned char *tag)
{
    for (int i = 0; i < 5; i++) {
        if (data[i] != tag[i]) {
            return 0;
        }
    }
    return 1;
}

ValueType detect_type(const unsigned char *data, int size)
{
    if (data == NULL || size < 5) {
        return TYPE_OTHER;
    }
    if (has_tag(data, TAG_BOOL) && size == 6) {
        return TYPE_BOOL;
    }
    if (has_tag(data, TAG_INT) && size == 9) {
        return TYPE_INT;
    }
    if (has_tag(data, TAG_FLOAT) && size == 9) {
        return TYPE_FLOAT;
    }

    if (has_tag(data, TAG_STRING) && size >= 6 && data[5] == size - 6) {
        return TYPE_STRING;
    }
    return TYPE_OTHER;
}

const char *type_name(ValueType type)
{
    switch (type) {
        case TYPE_BOOL:   return "bool";
        case TYPE_INT:    return "int";
        case TYPE_FLOAT:  return "float";
        case TYPE_STRING: return "string";
        default:          return "inny";
    }
}

int record_fill(Record *r, int id, const char *name, const unsigned char *data, int size)
{
    if (id <= 0 || name == NULL || data == NULL || size <= 0) {
        return 0;
    }
    if (strlen(name) == 0 || strlen(name) > NAME_MAX_LEN) {
        return 0;
    }

    unsigned char *copy = malloc(size);
    if (copy == NULL) {
        return 0;
    }
    for (int i = 0; i < size; i++) {
        copy[i] = data[i];
    }

    r->id = id;
    strcpy(r->name, name);
    r->data = copy;
    r->data_size = size;
    r->type = detect_type(copy, size);
    return 1;
}

const unsigned char *type_tag(ValueType type)
{
    if (type == TYPE_BOOL) {
        return TAG_BOOL;
    }
    if (type == TYPE_INT) {
        return TAG_INT;
    }
    if (type == TYPE_FLOAT) {
        return TAG_FLOAT;
    }
    if (type == TYPE_STRING) {
        return TAG_STRING;
    }
    return NULL;
}

void record_clear(Record *r)
{
    free(r->data);
    r->data = NULL;
    r->data_size = 0;
}