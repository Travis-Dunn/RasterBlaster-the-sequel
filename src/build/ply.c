#include "ply.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * ply.c - ASCII PLY loader
 *
 * Strategy:
 *   1. Parse the header to learn vertex count, face count,
 *      and which properties each vertex has (and in what order).
 *   2. Build a VertexFormat from the discovered properties.
 *   3. Allocate vertex and index buffers.
 *   4. Parse vertex lines, writing each property into the
 *      correct offset within the interleaved vertex buffer.
 *   5. Parse face lines into the index buffer.
 *
 * We track properties as an ordered list of "slots." Each slot
 * knows which attribute it belongs to and which component within
 * that attribute it fills (e.g. ny is NORMAL, component 1).
 * Unknown properties are recorded as skips.
 */

#define MAX_LINE    512
#define MAX_PROPS   32

/* What kind of data a property maps to */
#define PROP_SKIP       0
#define PROP_FLOAT      1   /* write a float at some offset */
#define PROP_UBYTE_NORM 2   /* write a ubyte at some offset */

typedef struct {
    int kind;           /* PROP_SKIP, PROP_FLOAT, or PROP_UBYTE_NORM */
    int attrIdx;        /* MESH_ATTR_IDX_* */
    int component;      /* component within the attribute (0-3) */
} PropSlot;

/* Known property name -> attribute mapping */
typedef struct {
    const char* name;
    int attrFlag;
    int attrIdx;
    int component;
} PropMapping;

static const PropMapping knownProps[] = {
    { "x",      MESH_ATTR_POSITION,  MESH_ATTR_IDX_POSITION,  0 },
    { "y",      MESH_ATTR_POSITION,  MESH_ATTR_IDX_POSITION,  1 },
    { "z",      MESH_ATTR_POSITION,  MESH_ATTR_IDX_POSITION,  2 },
    { "nx",     MESH_ATTR_NORMAL,    MESH_ATTR_IDX_NORMAL,    0 },
    { "ny",     MESH_ATTR_NORMAL,    MESH_ATTR_IDX_NORMAL,    1 },
    { "nz",     MESH_ATTR_NORMAL,    MESH_ATTR_IDX_NORMAL,    2 },
    { "s",      MESH_ATTR_TEXCOORD0, MESH_ATTR_IDX_TEXCOORD0, 0 },
    { "t",      MESH_ATTR_TEXCOORD0, MESH_ATTR_IDX_TEXCOORD0, 1 },
    { "red",    MESH_ATTR_COLOR,     MESH_ATTR_IDX_COLOR,     0 },
    { "green",  MESH_ATTR_COLOR,     MESH_ATTR_IDX_COLOR,     1 },
    { "blue",   MESH_ATTR_COLOR,     MESH_ATTR_IDX_COLOR,     2 },
    { "alpha",  MESH_ATTR_COLOR,     MESH_ATTR_IDX_COLOR,     3 },
    { NULL, 0, 0, 0 }
};

/*
 * Returns 1 if the PLY type string is an integer type
 * (uchar, uint8, short, int, etc), 0 if float/double.
 */
static int IsIntType(const char* typeStr) {
    if (strcmp(typeStr, "float") == 0) return 0;
    if (strcmp(typeStr, "float32") == 0) return 0;
    if (strcmp(typeStr, "double") == 0) return 0;
    if (strcmp(typeStr, "float64") == 0) return 0;
    return 1;
}

int PlyLoad(Arena* arena, const char* path, Mesh* out) {
    FILE* f;
    char line[MAX_LINE];
    char word[64], typeStr[64], nameStr[64];

    unsigned long vertCount, faceCount;
    int inVertexElement, inFaceElement;
    PropSlot props[MAX_PROPS];
    int propCount;
    unsigned short attrFlags;

    unsigned char* vBuf;
    unsigned int* eBuf;
    unsigned long vi, fi;
    int pi;

    f = fopen(path, "r");
    if (!f) {
        printf("PlyLoad: can't open '%s'\n", path);
        return PLY_ERR_FILE;
    }

    /* --- Check magic --- */
    if (!fgets(line, MAX_LINE, f) || strncmp(line, "ply", 3) != 0) {
        fclose(f);
        return PLY_ERR_HEADER;
    }

    /* --- Parse header --- */
    vertCount = 0;
    faceCount = 0;
    inVertexElement = 0;
    inFaceElement = 0;
    propCount = 0;
    attrFlags = 0;

    while (fgets(line, MAX_LINE, f)) {
        /* strip newline */
        {
            unsigned long len = strlen(line);
            while (len > 0 && (line[len-1] == '\n' || line[len-1] == '\r'))
                line[--len] = '\0';
        }

        if (strcmp(line, "end_header") == 0) {
            break;
        }

        if (strncmp(line, "format ", 7) == 0) {
            if (strncmp(line + 7, "ascii", 5) != 0) {
                printf("PlyLoad: only ASCII format supported\n");
                fclose(f);
                return PLY_ERR_FORMAT;
            }
            continue;
        }

        if (strncmp(line, "comment", 7) == 0) {
            continue;
        }

        if (strncmp(line, "element ", 8) == 0) {
            unsigned long count = 0;
            if (sscanf(line, "element %63s %lu", word, &count) == 2) {
                if (strcmp(word, "vertex") == 0) {
                    vertCount = count;
                    inVertexElement = 1;
                    inFaceElement = 0;
                } else if (strcmp(word, "face") == 0) {
                    faceCount = count;
                    inVertexElement = 0;
                    inFaceElement = 1;
                } else {
                    inVertexElement = 0;
                    inFaceElement = 0;
                }
            }
            continue;
        }

        /* Vertex properties */
        if (inVertexElement
                && sscanf(line, "property %63s %63s", typeStr, nameStr) == 2
                && strncmp(line, "property list", 13) != 0) {
            const PropMapping* pm;
            int found;

            if (propCount >= MAX_PROPS) continue;

            found = 0;
            for (pm = knownProps; pm->name; ++pm) {
                if (strcmp(nameStr, pm->name) == 0) {
                    props[propCount].attrIdx = pm->attrIdx;
                    props[propCount].component = pm->component;

                    if (pm->attrIdx == MESH_ATTR_IDX_COLOR
                            && IsIntType(typeStr)) {
                        props[propCount].kind = PROP_UBYTE_NORM;
                    } else {
                        props[propCount].kind = PROP_FLOAT;
                    }

                    attrFlags |= (unsigned short)pm->attrFlag;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                props[propCount].kind = PROP_SKIP;
                props[propCount].attrIdx = 0;
                props[propCount].component = 0;
            }

            ++propCount;
            continue;
        }

        /* Face property (we just note that faces exist; we already
         * have faceCount from the element line) */
    }

    if (vertCount == 0) {
        printf("PlyLoad: no vertices\n");
        fclose(f);
        return PLY_ERR_HEADER;
    }

    if (!(attrFlags & MESH_ATTR_POSITION)) {
        printf("PlyLoad: vertex element has no x/y/z\n");
        fclose(f);
        return PLY_ERR_NO_POSITION;
    }

    /* --- Build vertex format and allocate buffers --- */
    VertexFormatBuild(&out->fmt, attrFlags);

    out->vBufSize = vertCount * out->fmt.stride;
    out->eBufSize = faceCount * 3 * sizeof(unsigned int);

    vBuf = (unsigned char*)ArenaAlloc(arena, out->vBufSize);
    if (!vBuf) {
        fclose(f);
        return PLY_ERR_ALLOC;
    }
    memset(vBuf, 0, out->vBufSize);

    eBuf = (unsigned int*)ArenaAlloc(arena, out->eBufSize);
    if (!eBuf) {
        free(vBuf);
        fclose(f);
        return PLY_ERR_ALLOC;
    }

    /* --- Parse vertex data --- */
    for (vi = 0; vi < vertCount; ++vi) {
        unsigned char* vertBase = vBuf + vi * out->fmt.stride;
        char* cursor;
        char* tok;

        if (!fgets(line, MAX_LINE, f)) {
            printf("PlyLoad: unexpected end of file at vertex %lu\n", vi);
            free(vBuf);
            free(eBuf);
            fclose(f);
            return PLY_ERR_DATA;
        }

        cursor = line;
        for (pi = 0; pi < propCount; ++pi) {
            float val;

            tok = strtok(pi == 0 ? cursor : NULL, " \t\n\r");
            if (!tok) {
                printf("PlyLoad: missing property at vertex %lu\n", vi);
                free(vBuf);
                free(eBuf);
                fclose(f);
                return PLY_ERR_DATA;
            }

            if (props[pi].kind == PROP_SKIP) {
                continue;
            }

            val = (float)atof(tok);

            if (props[pi].kind == PROP_UBYTE_NORM) {
                /* Integer color: value is 0-255, store as ubyte */
                unsigned char byteVal;
                int iv = (int)(val + 0.5f);
                if (iv < 0) iv = 0;
                if (iv > 255) iv = 255;
                byteVal = (unsigned char)iv;
                *(vertBase + out->fmt.offsets[props[pi].attrIdx]
                        + props[pi].component) = byteVal;
            } else {
                /* Float attribute */
                float* dst = (float*)(vertBase
                        + out->fmt.offsets[props[pi].attrIdx]
                        + props[pi].component * sizeof(float));
                *dst = val;
            }
        }
    }

    /* Default alpha to 255 for all vertices if color is present.
     * If the file had an alpha property, it already overwrote this
     * during parsing. If not, the memset left it at 0, so fix it. */
    if (attrFlags & MESH_ATTR_COLOR) {
        int hasAlpha = 0;
        for (pi = 0; pi < propCount; ++pi) {
            if (props[pi].kind != PROP_SKIP
                    && props[pi].attrIdx == MESH_ATTR_IDX_COLOR
                    && props[pi].component == 3) {
                hasAlpha = 1;
                break;
            }
        }
        if (!hasAlpha) {
            for (vi = 0; vi < vertCount; ++vi) {
                unsigned char* vertBase = vBuf + vi * out->fmt.stride;
                *(vertBase + out->fmt.offsets[MESH_ATTR_IDX_COLOR] + 3)
                    = 255;
            }
        }
    }

    /* --- Parse face data --- */
    for (fi = 0; fi < faceCount; ++fi) {
        unsigned int idx0, idx1, idx2;
        int count;

        if (!fgets(line, MAX_LINE, f)) {
            printf("PlyLoad: unexpected end of file at face %lu\n", fi);
            free(vBuf);
            free(eBuf);
            fclose(f);
            return PLY_ERR_DATA;
        }

        if (sscanf(line, "%d %u %u %u", &count, &idx0, &idx1, &idx2) != 4
                || count != 3) {
            printf("PlyLoad: non-triangle face at face %lu "
                    "(count=%d)\n", fi, count);
            free(vBuf);
            free(eBuf);
            fclose(f);
            return PLY_ERR_DATA;
        }

        eBuf[fi * 3 + 0] = idx0;
        eBuf[fi * 3 + 1] = idx1;
        eBuf[fi * 3 + 2] = idx2;
    }

    fclose(f);

    /* --- Fill Mesh --- */
    out->vBuf = (float*)vBuf;
    out->eBuf = eBuf;
    out->indexCount = faceCount * 3;
    out->vBufHandle = 0;
    out->eBufHandle = 0;

    printf("PlyLoad: '%s' - %lu verts, %lu faces, stride %d bytes, "
            "attrs 0x%04x\n",
            path, vertCount, faceCount, out->fmt.stride, attrFlags);

    return PLY_SUCCESS;
}
