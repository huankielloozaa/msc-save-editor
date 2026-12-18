#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include "value.h"


static int read_int(const unsigned char *p)
{
    unsigned int u = p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned int)p[3] << 24);
    return (int)u;
}

static void write_int(unsigned char *p, int value)
{
    unsigned int u = (unsigned int)value;
    p[0] = u & 255;
    p[1] = (u >> 8) & 255;
    p[2] = (u >> 16) & 255;
    p[3] = (u >> 24) & 255;
}


static float read_float(const unsigned char *p)
{
    float value;
    unsigned char *bytes = (unsigned char *)&value;
    for (int i = 0; i < 4; i++) {
        bytes[i] = p[i];
    }
    return value;
}

static void write_float(unsigned char *p, float value)
{
    unsigned char *bytes = (unsigned char *)&value;
    for (int i = 0; i < 4; i++) {
        p[i] = bytes[i];
    }
}

void value_to_text(const Record *r, char *text, int size)
{
    const unsigned char *d = r->data;

    if (r->type == TYPE_BOOL) {
        snprintf(text, size, "%s", d[5] ? "tak" : "nie");
    } else if (r->type == TYPE_INT) {
        snprintf(text, size, "%d", read_int(d + 5));
    } else if (r->type == TYPE_FLOAT) {
        snprintf(text, size, "%.7g", read_float(d + 5));
    } else if (r->type == TYPE_STRING) {
        int len = d[5];
        int i;
        for (i = 0; i < len && i < size - 1; i++) {
            char c = (char)d[6 + i];
            if (c < 32 || c > 126) {
                c = '?';
            }
            text[i] = c;
        }
        text[i] = '\0';
    } else {
        snprintf(text, size, "(dane binarne, %d bajtow)", r->data_size);
    }
}

void record_print(const Record *r)
{
    char text[200];
    value_to_text(r, text, 200);
    printf("%d. %s = %s (%s)\n", r->id, r->name, text, type_name(r->type));
}

int value_as_number(const Record *r, double *number)
{
    if (r->type == TYPE_INT) {
        *number = read_int(r->data + 5);
        return 1;
    }
    if (r->type == TYPE_FLOAT) {
        *number = read_float(r->data + 5);
        return 1;
    }
    return 0;
}

int value_set_from_text(Record *r, const char *text)
{
    if (r->type == TYPE_BOOL) {
        if (strcmp(text, "tak") == 0 || strcmp(text, "1") == 0) {
            r->data[5] = 1;
        } else if (strcmp(text, "nie") == 0 || strcmp(text, "0") == 0) {
            r->data[5] = 0;
        } else {
            return 0;
        }
        return 1;
    }

    if (r->type == TYPE_INT) {
        char *end;
        errno = 0;
        long value = strtol(text, &end, 10);
        if (end == text || *end != '\0' || errno != 0 || value > INT_MAX || value < INT_MIN) {
            return 0;
        }
        write_int(r->data + 5, (int)value);
        return 1;
    }

    if (r->type == TYPE_FLOAT) {
        char copy[64];
        if (strlen(text) >= 64) {
            return 0;
        }
        strcpy(copy, text);
        for (int i = 0; copy[i] != '\0'; i++) {
            if (copy[i] == ',') {
                copy[i] = '.';      
            }
        }
        char *end;
        errno = 0;
        double value = strtod(copy, &end);
        if (end == copy || *end != '\0' || errno != 0 || value != value
            || value > 3.0e38 || value < -3.0e38) {
            return 0;
        }
        write_float(r->data + 5, (float)value);
        return 1;
    }

    if (r->type == TYPE_STRING) {
        int len = strlen(text);
        if (len > 127) {
            return 0;
        }
        for (int i = 0; i < len; i++) {
            if (text[i] < 32 || text[i] > 126) {
                return 0;           
            }
        }

        
        int new_size = 6 + len;
        unsigned char *new_data = realloc(r->data, new_size);
        if (new_data == NULL) {
            return 0;               
        }
        r->data = new_data;
        r->data_size = new_size;
        r->data[5] = len;
        for (int i = 0; i < len; i++) {
            r->data[6 + i] = (unsigned char)text[i];
        }
        return 1;
    }

    return 0;   
}