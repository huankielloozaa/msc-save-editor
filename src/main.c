#include <stdio.h>
#include "record.h"

int main(void)
{
    
    unsigned char bool_data[6] = {0xFF, 0x9C, 0x7C, 0x4D, 0xAD, 0x00};

    Record r;
    if (record_fill(&r, 1, "PlayerTattoo", bool_data, 6) == 0) {
        printf("Blad: nie udalo sie utworzyc rekordu.\n");
        return 1;
    }

    printf("Rekord %d: %s, typ: %s, bajtow: %d\n",
           r.id, r.name, type_name(r.type), r.data_size);

    record_clear(&r);
    return 0;
}