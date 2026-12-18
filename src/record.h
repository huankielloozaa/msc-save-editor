#ifndef RECORD_H
#define RECORD_H

#define NAME_MAX_LEN 100

typedef enum {
    TYPE_BOOL,
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_STRING,
    TYPE_OTHER
} ValueType;


typedef struct {
    int id;                      
    char name[NAME_MAX_LEN + 1]; 
    ValueType type;              
    unsigned char *data;         
    int data_size;               
} Record;

typedef struct Node {
    Record record;
    struct Node *next;
} Node;

ValueType detect_type(const unsigned char *data, int size);

const char *type_name(ValueType type);

const unsigned char *type_tag(ValueType type);

int record_fill(Record *r, int id, const char *name, const unsigned char *data, int size);

void record_clear(Record *r);

#endif