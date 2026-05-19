#include "mesh.h"
#include "gl_bindings.h"

/*
 * Attribute sizes in bytes, indexed by MESH_ATTR_IDX_*.
 * Must match the order of the flag bits / index defines.
 */
static const unsigned short attrSizes[MESH_ATTR_COUNT] = {
    12, /* POSITION    - vec3  (3 floats) */
    12, /* NORMAL      - vec3  (3 floats) */
     8, /* TEXCOORD0   - vec2  (2 floats) */
     8, /* TEXCOORD1   - vec2  (2 floats) */
     4, /* COLOR       - rgba8 (4 ubytes) */
    12, /* TANGENT     - vec3  (3 floats) */
    12, /* BITANGENT   - vec3  (3 floats) */
    16, /* BONEWEIGHTS - vec4  (4 floats) */
    16  /* BONEINDICES - vec4  (4 floats) */
};

void VertexFormatBuild(VertexFormat* fmt, unsigned short attrs) {
    unsigned short offset;
    int i;

    fmt->attrs = attrs;
    offset = 0;

    for (i = 0; i < MESH_ATTR_COUNT; ++i) {
        if (attrs & (1 << i)) {
            fmt->offsets[i] = offset;
            offset += attrSizes[i];
        } else {
            fmt->offsets[i] = 0;
        }
    }

    fmt->stride = offset;
}

int MeshUpload(Mesh* m) {
    glGenBuffers(1, &m->vBufHandle);
    glBindBuffer(GL_ARRAY_BUFFER, m->vBufHandle);
    glBufferData(GL_ARRAY_BUFFER, m->vBufSize, m->vBuf, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glGenBuffers(1, &m->eBufHandle);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m->eBufHandle);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m->eBufSize, m->eBuf,
            GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    m->indexCount = m->eBufSize / sizeof(unsigned int);

    return MESH_UPLOAD_SUCCESS;
}

void MeshBind(Mesh* m, const GLint attrLocs[MESH_ATTR_COUNT]) {
    int i;

    glBindBuffer(GL_ARRAY_BUFFER, m->vBufHandle);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m->eBufHandle);

    for (i = 0; i < MESH_ATTR_COUNT; ++i) {
        if (!(m->fmt.attrs & (1 << i))) continue;
        if (attrLocs[i] < 0) continue;

        glEnableVertexAttribArray(attrLocs[i]);

        if (i == MESH_ATTR_IDX_COLOR) {
            /* RGBA8: 4 unsigned bytes, normalized to [0,1] */
            glVertexAttribPointer(attrLocs[i], 4, GL_UNSIGNED_BYTE,
                    GL_TRUE, m->fmt.stride,
                    (void*)(size_t)m->fmt.offsets[i]);
        } else {
            /* Figure out component count from the size table */
            int components = attrSizes[i] / sizeof(float);
            glVertexAttribPointer(attrLocs[i], components, GL_FLOAT,
                    GL_FALSE, m->fmt.stride,
                    (void*)(size_t)m->fmt.offsets[i]);
        }
    }
}

void MeshUnbind(Mesh* m, const GLint attrLocs[MESH_ATTR_COUNT]) {
    int i;

    for (i = 0; i < MESH_ATTR_COUNT; ++i) {
        if (!(m->fmt.attrs & (1 << i))) continue;
        if (attrLocs[i] < 0) continue;
        glDisableVertexAttribArray(attrLocs[i]);
    }

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void MeshDestroy(Mesh* m) {
    if (m->vBufHandle) {
        glDeleteBuffers(1, &m->vBufHandle);
        m->vBufHandle = 0;
    }
    if (m->eBufHandle) {
        glDeleteBuffers(1, &m->eBufHandle);
        m->eBufHandle = 0;
    }
}