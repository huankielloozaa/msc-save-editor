#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "save_io.h"
#include "list.h"


static unsigned char *read_file(const char *path, int *size)
{
    FILE *f = fopen(path, "rb");
    if (f == NULL) {
        printf("Blad: nie mozna otworzyc pliku %s\n", path);
        return NULL;
    }

    fseek(f, 0, SEEK_END);
    long length = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (length <= 0) {
        printf("Blad: plik jest pusty lub nie da sie odczytac jego rozmiaru \n");
        fclose(f);
        return NULL;
    }

    unsigned char *buffer = malloc(length);
    if (buffer == NULL) {
        printf("Blad: brak pamieci.\n");
        fclose(f);
        return NULL;
    }

    long got = fread(buffer, 1, length, f);
    fclose(f);
    if (got != length) {
        printf("Blad: nie udalo sie wczytac calego pliku \n");
        free(buffer);
        return NULL;
    }

    *size = (int)length;
    return buffer;
}


static int fail(const char *message, int position, unsigned char *buffer, Node **head)
{
    printf("Blad w pliku (bajt %d): %s\n", position, message);
    free(buffer);
    list_free(head);
    return 0;
}

int load_save(const char *path, Node **head)
{
    int size = 0;
    unsigned char *buffer = read_file(path, &size);
    if (buffer == NULL) {
        return 0;
    }

    int pos = 0;   
    int id = 1;    

    while (pos < size) {
        if (buffer[pos] != '~') {
            return fail("brak znaku '~' na poczatku rekordu", pos, buffer, head);
        }
        if (pos + 2 > size) {
            return fail("plik urwany w srodku rekordu", pos, buffer, head);
        }

        int name_len = buffer[pos + 1];
        if (name_len == 0 || name_len > NAME_MAX_LEN) {
            return fail("zla dlugosc nazwy rekordu", pos, buffer, head);
        }
        if (pos + 2 + name_len + 4 > size) {
            return fail("plik urwany w srodku rekordu", pos, buffer, head);
        }

        char name[NAME_MAX_LEN + 1];
        for (int i = 0; i < name_len; i++) {
            name[i] = (char)buffer[pos + 2 + i];
        }
        name[name_len] = '\0';

        
        int p = pos + 2 + name_len;
        unsigned int length = buffer[p]
                            | (buffer[p + 1] << 8)
                            | (buffer[p + 2] << 16)
                            | ((unsigned int)buffer[p + 3] << 24);
        if (length < 2 || length > 100000000) {
            return fail("zla dlugosc rekordu", pos, buffer, head);
        }
        int body_len = (int)length;
        int body_start = p + 4;
        if (body_len > size - body_start) {
            return fail("plik urwany w srodku rekordu", pos, buffer, head);
        }
        if (buffer[body_start + body_len - 1] != '{') {
            return fail("brak znaku '{' na koncu rekordu", pos, buffer, head);
        }

        
        if (list_add_end(head, id, name, buffer + body_start, body_len - 1) == 0) {
            return fail("nie mozna dodac rekordu (powtorzona nazwa albo brak pamieci)", pos, buffer, head);
        }

        id++;
        pos = body_start + body_len;
    }

    free(buffer);
    return 1;
}

int save_to_file(const char *path, Node *head)
{
    FILE *f = fopen(path, "wb");
    if (f == NULL) {
        printf("Blad: nie mozna utworzyc pliku %s\n", path);
        return 0;
    }

    Node *current = head;
    while (current != NULL) {
        Record *r = &current->record;
        int name_len = strlen(r->name);
        int body_len = r->data_size + 1;   

        fputc('~', f);
        fputc(name_len, f);
        fwrite(r->name, 1, name_len, f);
        fputc(body_len & 255, f);
        fputc((body_len >> 8) & 255, f);
        fputc((body_len >> 16) & 255, f);
        fputc((body_len >> 24) & 255, f);
        fwrite(r->data, 1, r->data_size, f);
        fputc('{', f);

        current = current->next;
    }

    if (ferror(f)) {
        printf("Blad podczas zapisu pliku %s\n", path);
        fclose(f);
        return 0;
    }
    if (fclose(f) != 0) {
        printf("Blad: nie udalo sie zamknac pliku %s\n", path);
        return 0;
    }
    return 1;
}