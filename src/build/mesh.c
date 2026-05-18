#include "mesh.h"
#include "gl_bindings.h"

int MeshUpload(Mesh* m) {
    glGenBuffers(1, &m->vBufHandle);
    glBindBuffer(GL_ARRAY_BUFFER, m->vBufHandle);
    glBufferData(GL_ARRAY_BUFFER, m->vBufSize, m->vBuf, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glGenBuffers(1, &m->eBufHandle);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m->eBufHandle);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m->eBufSize, m->eBuf, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    return 0;
}
