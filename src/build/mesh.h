#ifndef MESH_H
#define MESH_H

#include "gl_bindings.h"

/*
 * Vertex attribute flags.
 *
 * Each flag indicates that the corresponding attribute is present
 * in the interleaved vertex buffer. The VertexFormat struct below
 * stores which are active, the byte stride, and each attribute's
 * byte offset within a vertex.
 *
 * These cover everything useful through the GL 2.1 era:
 *   - position, normal, texcoord, color for basic rendering
 *   - second texcoord set for lightmaps / detail textures
 *   - tangent + bitangent for normal mapping
 *   - bone weights + indices for skeletal animation
 */
#define MESH_ATTR_POSITION      0x0001  /* vec3  (3 floats, 12 bytes) */
#define MESH_ATTR_NORMAL        0x0002  /* vec3  (3 floats, 12 bytes) */
#define MESH_ATTR_TEXCOORD0     0x0004  /* vec2  (2 floats,  8 bytes) */
#define MESH_ATTR_TEXCOORD1     0x0008  /* vec2  (2 floats,  8 bytes) */
#define MESH_ATTR_COLOR         0x0010  /* rgba8 (4 ubytes,  4 bytes) */
#define MESH_ATTR_TANGENT       0x0020  /* vec3  (3 floats, 12 bytes) */
#define MESH_ATTR_BITANGENT     0x0040  /* vec3  (3 floats, 12 bytes) */
#define MESH_ATTR_BONEWEIGHTS   0x0080  /* vec4  (4 floats, 16 bytes) */
#define MESH_ATTR_BONEINDICES   0x0100  /* vec4  (4 floats, 16 bytes) */

#define MESH_ATTR_COUNT 9

/*
 * Vertex attribute indices.
 *
 * Used to index into VertexFormat.offsets[]. Matches the order
 * of the flag bits above.
 */
#define MESH_ATTR_IDX_POSITION      0
#define MESH_ATTR_IDX_NORMAL        1
#define MESH_ATTR_IDX_TEXCOORD0     2
#define MESH_ATTR_IDX_TEXCOORD1     3
#define MESH_ATTR_IDX_COLOR         4
#define MESH_ATTR_IDX_TANGENT       5
#define MESH_ATTR_IDX_BITANGENT     6
#define MESH_ATTR_IDX_BONEWEIGHTS   7
#define MESH_ATTR_IDX_BONEINDICES   8

typedef struct {
    unsigned short attrs;               /* bitmask of MESH_ATTR_* */
    unsigned short stride;              /* bytes per vertex */
    unsigned short offsets[MESH_ATTR_COUNT]; /* byte offset per attribute */
} VertexFormat;

/*
 * Build a VertexFormat from a bitmask of MESH_ATTR_* flags.
 * Computes stride and offsets. Attributes are packed in flag
 * order (position first, bone indices last) with no padding.
 */
void VertexFormatBuild(VertexFormat* fmt, unsigned short attrs);

typedef struct {
    float* vBuf;
    unsigned int* eBuf;
    unsigned int vBufSize;      /* bytes */
    unsigned int eBufSize;      /* bytes */
    unsigned int indexCount;    /* number of indices */
    GLuint vBufHandle;
    GLuint eBufHandle;
    VertexFormat fmt;
} Mesh;

#define MESH_UPLOAD_SUCCESS 0

/*
 * Upload vertex and index data to the GPU.
 * vBuf, eBuf, vBufSize, eBufSize, and fmt must be set first.
 * Returns MESH_UPLOAD_SUCCESS on success.
 */
int MeshUpload(Mesh* m);

/*
 * Bind the mesh buffers and set up vertex attribute pointers
 * based on the vertex format. attrLocs maps each attribute index
 * (MESH_ATTR_IDX_*) to its shader location (glGetAttribLocation).
 * Pass -1 for attributes the shader doesn't use.
 *
 * This binds the VBO and EBO but does not call glDrawElements.
 */
void MeshBind(Mesh* m, const GLint attrLocs[MESH_ATTR_COUNT]);

/*
 * Disable vertex attribute arrays and unbind buffers.
 * Call after drawing.
 */
void MeshUnbind(Mesh* m, const GLint attrLocs[MESH_ATTR_COUNT]);

/*
 * Delete GPU buffers.
 */
void MeshDestroy(Mesh* m);

#endif /* MESH_H */