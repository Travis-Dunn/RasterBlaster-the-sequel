#ifndef MESH_H
#define MESH_H

#include "win32.h"

#define MESH_UPLOAD_SUCCESS 0

typedef struct {
    float* vBuf;
    unsigned* eBuf;
    unsigned vBufSize;
    unsigned eBufSize;
    GLuint vBufHandle;
    GLuint eBufHandle;
} Mesh;

int MeshUpload(Mesh* m);

#endif /* MESH_H */
