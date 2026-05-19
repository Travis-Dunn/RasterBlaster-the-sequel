#include "arena_platform.h"
#include <stddef.h>
#include <stdio.h>

#define ARENA_ALIGN (sizeof(void*))
#define ALIGN_UP(x, a) (((x) + (a) - 1) & ~((a) - 1))

void* ArenaAlloc(Arena* a, unsigned long size) {
    unsigned long aligned;
    void* ptr;

    aligned = ALIGN_UP(a->offset, ARENA_ALIGN);
    if (aligned + size > a->size) {
        printf("ArenaAlloc: failed (%lu bytes, %lu/%lu used)\n",
                size, a->offset, a->size);

        return 0;
    }

    ptr = a->buf + aligned;
    a->offset = aligned + size;
    printf("ArenaAlloc: %lu bytes (%lu/%lu used)\n",
            size, a->offset, a->size);

    return ptr;
}

void ArenaClear(Arena* a) {
    a->offset = 0;
}
