#ifndef PLY_H
#define PLY_H

#include "arena.h"
#include "mesh.h"

#define PLY_SUCCESS             0
#define PLY_ERR_FILE            1   /* couldn't open file */
#define PLY_ERR_HEADER          2   /* malformed header */
#define PLY_ERR_FORMAT          3   /* unsupported format (binary) */
#define PLY_ERR_ALLOC           4   /* malloc failed */
#define PLY_ERR_DATA            5   /* unexpected data while parsing */
#define PLY_ERR_NO_POSITION     6   /* vertex element has no x/y/z */

/*
 * Parse an ASCII PLY file and fill a Mesh.
 *
 * On success, returns PLY_SUCCESS. The Mesh will have:
 *   - vBuf, eBuf heap-allocated (caller must free)
 *   - vBufSize, eBufSize set
 *   - fmt built from the properties found in the file
 *   - vBufHandle, eBufHandle zeroed (not uploaded)
 *   - indexCount set
 *
 * Recognized vertex properties:
 *   x, y, z          -> MESH_ATTR_POSITION
 *   nx, ny, nz       -> MESH_ATTR_NORMAL
 *   s, t             -> MESH_ATTR_TEXCOORD0
 *   red, green, blue (+ optional alpha) -> MESH_ATTR_COLOR
 *
 * Face elements must use "vertex_indices" list property
 * with 3 indices per face (triangles only).
 *
 * On failure, returns one of the PLY_ERR_* codes and the
 * Mesh is left in an undefined state.
 */
int PlyLoad(Arena* arena, const char* path, Mesh* out);

#endif /* PLY_H */
