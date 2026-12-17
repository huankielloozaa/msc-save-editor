#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include "save_io.h"
#include "value.h"


static int read_line(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }
    int len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        
        int c = getchar();
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
    }
    return 1;
}


static Node *ask_for_record(Node *head)
{
    char line[200];
    printf("Podaj numer lub nazwe rekordu: ");
    read_line(line, 200);

    char *end;
    long number = strtol(line, &end, 10);
    Node *found;
    if (end != line && *end == '\0') {
        found = list_find_by_id(head, (int)number);
    } else {
        found = list_find_by_name(head, line);
    }

    if (found == NULL) {
        printf("Nie znaleziono takiego rekordu.\n");
    }
    return found;
}

static void show_all(Node *head)
{
    char line[200];
    printf("Ile rekordow wyswietlic? (0 = wszystkie): ");
    read_line(line, 200);
    int limit = atoi(line);
    list_print(head, limit);
}

static void find_record(Node *head)
{
    Node *found = ask_for_record(head);
    if (found != NULL) {
        record_print(&found->record);
    }
}


static int edit_record(Node *head)
{
    Node *found = ask_for_record(head);
    if (found == NULL) {
        return 0;
    }
    if (found->record.type == TYPE_OTHER) {
        printf("Rekordow tego typu nie edytujemy.\n");
        record_print(&found->record);
        return 0;
    }

    printf("Obecnie: ");
    record_print(&found->record);
    if (found->record.type == TYPE_BOOL) {
        printf("Nowa wartosc (tak/nie): ");
    } else {
        printf("Nowa wartosc: ");
    }

    char line[200];
    read_line(line, 200);
    if (value_set_from_text(&found->record, line) == 0) {
        printf("Niepoprawna wartosc, nic nie zmieniono.\n");
        return 0;
    }
    printf("Zmieniono: ");
    record_print(&found->record);
    return 1;
}


static int save_record_list(Node *head, const char *input_path)
{
    char path[200];
    printf("Podaj nazwe pliku do zapisu: ");
    read_line(path, 200);
    if (strlen(path) == 0) {
        printf("Nie podano nazwy pliku.\n");
        return 0;
    }
    if (strcmp(path, input_path) == 0) {
        printf("Na razie nie nadpisujemy pliku zrodlowego. Podaj inna nazwe.\n");
        return 0;
    }
    if (save_to_file(path, head) == 0) {
        return 0;
    }
    printf("Zapisano do pliku %s\n", path);
    return 1;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Uzycie: %s plik_zapisu\n", argv[0]);
        return 1;
    }

    Node *head = NULL;
    if (load_save(argv[1], &head) == 0) {
        return 1;
    }
    printf("Wczytano %d rekordow z pliku %s\n", list_count(head), argv[1]);

    int changed = 0;   
    int running = 1;
    while (running) {
        printf("\n===== Edytor zapisu My Summer Car =====\n");
        printf("1. Wyswietl rekordy\n");
        printf("2. Znajdz rekord\n");
        printf("3. Zmien wartosc rekordu\n");
        printf("4. Zapisz do pliku\n");
        printf("0. Wyjscie\n");
        printf("Wybor: ");

        char line[200];
        if (read_line(line, 200) == 0) {
            break;
        }

        char *end;
        long choice = strtol(line, &end, 10);
        if (end == line || *end != '\0') {
            printf("Wpisz numer opcji z menu.\n");
            continue;
        }

        if (choice == 1) {
            show_all(head);
        } else if (choice == 2) {
            find_record(head);
        } else if (choice == 3) {
            if (edit_record(head) == 1) {
                changed = 1;
            }
        } else if (choice == 4) {
            if (save_record_list(head, argv[1]) == 1) {
                changed = 0;
            }
        } else if (choice == 0) {
            if (changed) {
                printf("Masz niezapisane zmiany. Wyjsc mimo to? (tak/nie): ");
                read_line(line, 200);
                if (strcmp(line, "tak") == 0) {
                    running = 0;
                }
            } else {
                running = 0;
            }
        } else {
            printf("Nie ma takiej opcji.\n");
        }
    }

    list_free(&head);
    return 0;
}