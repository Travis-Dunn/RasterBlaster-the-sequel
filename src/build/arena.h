#ifndef ARENA_H
#define ARENA_H

typedef struct Arena Arena;

Arena* ArenaCreate(unsigned long size);
void ArenaDestroy(Arena* a);
void* ArenaAlloc(Arena* a, unsigned long size);
void ArenaClear(Arena* a);

#endif /* ARENA_H */
