#ifndef ARENA_PLATFORM_H
#define ARENA_PLATFORM_H

#include "arena.h"

struct Arena {
    unsigned char* buf;
    unsigned long size;
    unsigned long offset;
};

Arena* ArenaCreate(unsigned long size);
void ArenaDestroy(Arena* a);

#endif /* ARENA_PLATFORM_H */
