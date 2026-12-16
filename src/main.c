#include <stdio.h>
#include "list.h"
#include "save_io.h"

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Uzycie: %s plik_zapisu [plik_wyjsciowy]\n", argv[0]);
        return 1;
    }

    Node *head = NULL;
    if (load_save(argv[1], &head) == 0) {
        return 1;
    }

    printf("Wczytano %d rekordow z pliku %s\n", list_count(head), argv[1]);

    
    int counts[5] = {0, 0, 0, 0, 0};
    Node *current = head;
    while (current != NULL) {
        counts[current->record.type]++;
        current = current->next;
    }
    printf("bool: %d, int: %d, float: %d, string: %d, inne: %d\n",
           counts[TYPE_BOOL], counts[TYPE_INT], counts[TYPE_FLOAT],
           counts[TYPE_STRING], counts[TYPE_OTHER]);

    
    printf("\nPierwsze rekordy:\n");
    int shown = 0;
    current = head;
    while (current != NULL && shown < 5) {
        printf("%d. %s (typ: %s, bajtow: %d)\n",
               current->record.id, current->record.name,
               type_name(current->record.type), current->record.data_size);
        current = current->next;
        shown++;
    }

    
    if (argc >= 3) {
        if (save_to_file(argv[2], head) == 1) {
            printf("\nZapisano do pliku %s\n", argv[2]);
        }
    }

    list_free(&head);
    return 0;
}