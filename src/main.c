#include <stdio.h>
#include "list.h"

int main(void)
{
    
    unsigned char bool_data[6]  = {0xFF, 0x9C, 0x7C, 0x4D, 0xAD, 0x00};
    unsigned char float_data[9] = {0xFF, 0x6B, 0xD7, 0x3E, 0x6E, 0x00, 0x80, 0x3B, 0x45};
    unsigned char int_data[9]   = {0xFF, 0x56, 0x08, 0xA8, 0xE2, 0x00, 0x00, 0x00, 0x00};

    Node *head = NULL;

    list_add_end(&head, 1, "PlayerTattoo", bool_data, 6);
    list_add_end(&head, 2, "PlayerMoney", float_data, 9);
    list_add_end(&head, 3, "PlayerCigarettes", int_data, 9);

    printf("Po dodaniu (%d rekordy):\n", list_count(head));
    list_print(head);

    
    if (list_add_end(&head, 2, "Inny", int_data, 9) == 0) {
        printf("\nNie dodano: numer 2 juz istnieje.\n");
    }

    Node *found = list_find_by_name(head, "PlayerMoney");
    if (found != NULL) {
        printf("Znaleziono: %d. %s\n", found->record.id, found->record.name);
    }

    list_remove_by_id(&head, 2);
    printf("\nPo usunieciu numeru 2 (%d rekordy):\n", list_count(head));
    list_print(head);

    list_free(&head);
    printf("\nPo zwolnieniu: %d rekordow.\n", list_count(head));
    return 0;
}