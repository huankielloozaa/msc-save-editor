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


static int confirm(const char *question)
{
    char line[200];
    printf("%s (tak/nie): ", question);
    read_line(line, 200);
    return strcmp(line, "tak") == 0;
}


static int read_number(const char *prompt, double *value)
{
    char line[200];
    printf("%s", prompt);
    read_line(line, 200);
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == ',') {
            line[i] = '.';
        }
    }
    char *end;
    *value = strtod(line, &end);
    if (end == line || *end != '\0' || *value != *value) {
        printf("To nie jest poprawna liczba.\n");
        return 0;
    }
    return 1;
}


static int ask_type(ValueType *type, int allow_other)
{
    char line[200];
    if (allow_other) {
        printf("Typ (1 - bool, 2 - int, 3 - float, 4 - string, 5 - inny): ");
    } else {
        printf("Typ (1 - bool, 2 - int, 3 - float, 4 - string): ");
    }
    read_line(line, 200);

    if (strcmp(line, "1") == 0) {
        *type = TYPE_BOOL;
    } else if (strcmp(line, "2") == 0) {
        *type = TYPE_INT;
    } else if (strcmp(line, "3") == 0) {
        *type = TYPE_FLOAT;
    } else if (strcmp(line, "4") == 0) {
        *type = TYPE_STRING;
    } else if (allow_other && strcmp(line, "5") == 0) {
        *type = TYPE_OTHER;
    } else {
        printf("Nie ma takiego typu.\n");
        return 0;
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


static int add_record(Node **head)
{
    char name[200];
    char value[200];
    ValueType type;

    printf("Nazwa nowego rekordu: ");
    read_line(name, 200);
    if (strlen(name) == 0) {
        printf("Nazwa nie moze byc pusta.\n");
        return 0;
    }
    if (list_find_by_name(*head, name) != NULL) {
        printf("Rekord o takiej nazwie juz istnieje.\n");
        return 0;
    }
    if (ask_type(&type, 0) == 0) {
        return 0;
    }
    printf("Wartosc: ");
    read_line(value, 200);

    if (list_add_new(head, name, type, value) == 0) {
        printf("Nie dodano rekordu (zla nazwa lub wartosc).\n");
        return 0;
    }
    printf("Dodano: ");
    record_print(&list_find_by_name(*head, name)->record);
    return 1;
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


static int delete_record(Node **head)
{
    Node *found = ask_for_record(*head);
    if (found == NULL) {
        return 0;
    }
    record_print(&found->record);
    if (confirm("Usunac ten rekord?") == 0) {
        printf("Anulowano.\n");
        return 0;
    }
    list_remove_by_id(head, found->record.id);
    printf("Usunieto.\n");
    return 1;
}

static int delete_by_prefix(Node **head)
{
    char prefix[200];
    printf("Usun rekordy, ktorych nazwa zaczyna sie od: ");
    read_line(prefix, 200);
    if (strlen(prefix) == 0) {
        printf("Poczatek nazwy nie moze byc pusty.\n");
        return 0;
    }

    int count = list_count_by_prefix(*head, prefix);
    if (count == 0) {
        printf("Zadna nazwa nie zaczyna sie od \"%s\".\n", prefix);
        return 0;
    }

    printf("Pasuje %d rekordow. Usuniecie rekordow moze zepsuc zapis w grze.\n", count);
    if (confirm("Na pewno usunac?") == 0) {
        printf("Anulowano.\n");
        return 0;
    }
    int removed = list_remove_by_prefix(head, prefix);
    printf("Usunieto %d rekordow.\n", removed);
    return 1;
}


static void show_filtered(Node *result)
{
    int count = list_count(result);
    if (count == 0) {
        printf("Brak pasujacych rekordow.\n");
        return;
    }
    printf("Znaleziono %d rekordow", count);
    if (count > 20) {
        printf(" (pokazano pierwsze 20)");
    }
    printf(":\n");
    list_print(result, 20);
}


static void filter_records(Node *head)
{
    char line[200];
    printf("Filtruj wedlug: 1 - fragmentu nazwy, 2 - typu, 3 - zakresu wartosci liczbowych: ");
    read_line(line, 200);

    Node *result = NULL;
    int ok = 0;

    if (strcmp(line, "1") == 0) {
        printf("Fragment nazwy: ");
        read_line(line, 200);
        if (strlen(line) == 0) {
            printf("Fragment nazwy nie moze byc pusty.\n");
            return;
        }
        ok = list_filter_by_name(head, line, &result);
    } else if (strcmp(line, "2") == 0) {
        ValueType type;
        if (ask_type(&type, 1) == 0) {
            return;
        }
        ok = list_filter_by_type(head, type, &result);
    } else if (strcmp(line, "3") == 0) {
        double min;
        double max;
        if (read_number("Od: ", &min) == 0 || read_number("Do: ", &max) == 0) {
            return;
        }
        if (min > max) {
            printf("Zakres jest odwrocony (od jest wieksze niz do).\n");
            return;
        }
        ok = list_filter_by_range(head, min, max, &result);
    } else {
        printf("Nie ma takiej opcji.\n");
        return;
    }

    if (ok == 0) {
        printf("Blad: brak pamieci podczas filtrowania.\n");
        return;
    }
    show_filtered(result);
    list_free(&result);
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

    int changed = 0;   /* 1 gdy sa zmiany, ktorych nie zapisano */
    int running = 1;
    while (running) {
        printf("\n===== Edytor zapisu My Summer Car =====\n");
        printf("1. Wyswietl rekordy\n");
        printf("2. Znajdz rekord\n");
        printf("3. Dodaj rekord\n");
        printf("4. Zmien wartosc rekordu\n");
        printf("5. Usun rekord\n");
        printf("6. Usun rekordy po poczatku nazwy\n");
        printf("7. Filtruj rekordy\n");
        printf("8. Zapisz do pliku\n");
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
            if (add_record(&head) == 1) {
                changed = 1;
            }
        } else if (choice == 4) {
            if (edit_record(head) == 1) {
                changed = 1;
            }
        } else if (choice == 5) {
            if (delete_record(&head) == 1) {
                changed = 1;
            }
        } else if (choice == 6) {
            if (delete_by_prefix(&head) == 1) {
                changed = 1;
            }
        } else if (choice == 7) {
            filter_records(head);
        } else if (choice == 8) {
            if (save_record_list(head, argv[1]) == 1) {
                changed = 0;
            }
        } else if (choice == 0) {
            if (changed) {
                if (confirm("Masz niezapisane zmiany. Wyjsc mimo to?")) {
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