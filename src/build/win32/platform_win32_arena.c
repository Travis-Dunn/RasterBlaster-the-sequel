#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include "../arena_platform.h"

Arena* ArenaCreate(unsigned long size) {
    Arena* a;
    void* mem;

    mem = VirtualAlloc(NULL, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!mem) {
        printf("ArenaCreate: VirtualAlloc failed (%lu bytes)\n", size);

        return NULL;
    }

    a = (Arena*)malloc(sizeof(Arena));
    if (!a) {
        printf("ArenaCreate: malloc failed for control block\n");

        VirtualFree(mem, 0, MEM_RELEASE);

        return NULL;
    }

    a->buf = (unsigned char*)mem;
    a->size = size;
    a->offset = 0;

    printf("ArenaCreate: %lu bytes at %p\n", size, (void*)a->buf);

    return a;
}

void ArenaDestroy(Arena* a) {
    if (a) {
        printf("ArenaDestroy: %lu bytes at %p\n", a->size, (void*)a->buf);

        if (a->buf) {
            VirtualFree(a->buf, 0, MEM_RELEASE);
        }
        free(a);
    }
}
