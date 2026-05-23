#include "demo.h"
#include "globals.h"
#include "gl_bindings.h"
#include "shader.h"
#include "maths.h"
#include "camera.h"
#include "mesh.h"
#include "object.h"
#include "material.h"
#include "texture.h"
#include "ply.h"
#include "bmp.h"

#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define CUBE_COUNT 4096

#define BOX_HALF_X 20.0f
#define BOX_HALF_Y 15.0f
#define BOX_HALF_Z 20.0f

#define GRAVITY 0.0f
#define DAMPING 0.99f

static char* vertSrc =
    "#version 120\n"
    "attribute vec3 a_position;\n"
    "attribute vec3 a_normal;\n"
    "attribute vec2 a_texCoord;\n"
    "uniform mat4 u_mvp;\n"
    "uniform mat4 u_model;\n"
    "varying vec3 v_worldPos;\n"
    "varying vec3 v_worldNormal;\n"
    "varying vec2 v_texCoord;\n"
    "void main() {\n"
    "   v_worldPos = (u_model * vec4(a_position, 1.0)).xyz;\n"
    "   v_worldNormal = normalize(mat3(u_model) * a_normal);\n"
    "   v_texCoord = a_texCoord;\n"
    "   gl_Position = u_mvp * vec4(a_position, 1.0);\n"
    "}\n";

static char* fragSrc =
    "#version 120\n"
    "uniform vec3 u_diffuse;\n"
    "uniform vec3 u_specular;\n"
    "uniform float u_shininess;\n"
    "uniform vec3 u_viewPos;\n"
    "uniform sampler2D u_texture;\n"
    "varying vec3 v_worldPos;\n"
    "varying vec3 v_worldNormal;\n"
    "varying vec2 v_texCoord;\n"
    "void main() {\n"
    "   vec4 texColor = texture2D(u_texture, v_texCoord);\n"
    "   float ambient = 0.15;\n"
    "   vec3 N = normalize(v_worldNormal);\n"
    "   vec3 L = normalize(vec3(1.0, 1.0, 1.0));\n"
    "   float diff = max(dot(N, L), 0.0);\n"
    "   vec3 V = normalize(u_viewPos - v_worldPos);\n"
    "   vec3 H = normalize(L + V);\n"
    "   float spec = pow(max(dot(N, H), 0.0), u_shininess);\n"
    "   vec3 color = texColor.rgb * u_diffuse * (ambient + diff)"
    " + u_specular * spec;\n"
    "   gl_FragColor = vec4(color, texColor.a);\n"
    "}\n";

static GLuint program;
static GLint loc_u_mvp;
static GLint loc_u_model;
static GLint loc_u_diffuse;
static GLint loc_u_specular;
static GLint loc_u_shininess;
static GLint loc_u_viewPos;
static GLint loc_u_texture;
static GLint attrLocs[MESH_ATTR_COUNT];
static Mat4 mvp;
static Camera cam;
static Mat4 vp;
static Mesh cubeMesh;
static Object cubeObjects[CUBE_COUNT];
static Vec3 cubeVelocities[CUBE_COUNT];
static Vec3 cubeRotSpeeds[CUBE_COUNT];
static Texture checkerTex;
static Mesh teapotMesh;
static Object teapotObject;
static Material teapotMaterial;
static Texture bmpTex;
static BmpImage bmp;

/* returns a float in [lo, hi] */
static float _RandRange(float lo, float hi) {
    return lo + (float)rand() / (float)RAND_MAX * (hi - lo);
}

void Init(void) {
    int i;
    float cube_verts[] = {
        /* pos                  normal               uv          */
    	/* front (+Z) */
    	-0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
    	 0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,  1.0f, 0.0f,
    	 0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
    	-0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,  0.0f, 1.0f,
    	/* back (-Z) */
    	 0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
    	-0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
    	-0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
    	 0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
    	/* left (-X) */
    	-0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
    	-0.5f, -0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
    	-0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
    	-0.5f,  0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
    	/* right (+X) */
     	 0.5f, -0.5f,  0.5f,   1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
    	 0.5f, -0.5f, -0.5f,   1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
    	 0.5f,  0.5f, -0.5f,   1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
    	 0.5f,  0.5f,  0.5f,   1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
    	/* top (+Y) */
    	-0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
    	 0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
    	 0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
    	-0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
    	/* bottom (-Y) */
    	-0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
    	 0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
    	 0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
    	-0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,  0.0f, 1.0f
    };

    unsigned int cube_indices[] = {
         0,  1,  2,   2,  3,  0,
         4,  5,  6,   6,  7,  4,
         8,  9, 10,  10, 11,  8,
        12, 13, 14,  14, 15, 12,
        16, 17, 18,  18, 19, 16,
        20, 21, 22,  22, 23, 20
    };

    unsigned char white[4] = { 255, 255, 255, 255 };
    unsigned char black[4] = { 40, 40, 40, 255 };

    /* First we allocate the arena. */
    g_arena = ArenaCreate(1024 * 256);

    /* procedurally create a checkerboard texture using a temp helper. */
    checkerTex = TextureMakeCheckerboard(64, 64, 16, white, black);

    if (BmpLoad("data/rock_finished_new_fmt.bmp", g_arena, &bmp) == BMP_SUCCESS) {
        TextureFromBmp(&bmpTex, &bmp);
    }
    /* resources like textures and meshes only need to be stored once, on the
     * vram. So keep only the handles CPU side, and free the data */
    ArenaClear(g_arena);

    srand((unsigned)time(0));

    /* create the shader program separately from the materials. */
    if (!(program = ShaderCreateProgram(vertSrc, fragSrc))) {
        fprintf(stderr, "Failed to create shader program!\n");
    }

    /* link up the uniform locations */
    loc_u_mvp = glGetUniformLocation(program, "u_mvp");
    loc_u_model = glGetUniformLocation(program, "u_model");
    loc_u_diffuse = glGetUniformLocation(program, "u_diffuse");
    loc_u_specular = glGetUniformLocation(program, "u_specular");
    loc_u_shininess = glGetUniformLocation(program, "u_shininess");
    loc_u_viewPos = glGetUniformLocation(program, "u_viewPos");
    loc_u_texture = glGetUniformLocation(program, "u_texture");

    /* Build attribute location table, and link attribute locations
     * -1 means the shader doesn't use that attribute.
     *  This is only necessary for the cubes. Creating the Mesh with the new
     *  pls file parser does this for you automatically. */
    for (i = 0; i < MESH_ATTR_COUNT; ++i) {
        attrLocs[i] = -1;
    }
    attrLocs[MESH_ATTR_IDX_POSITION] =
        glGetAttribLocation(program, "a_position");
    attrLocs[MESH_ATTR_IDX_NORMAL] =
        glGetAttribLocation(program, "a_normal");
    attrLocs[MESH_ATTR_IDX_TEXCOORD0] =
        glGetAttribLocation(program, "a_texCoord");

    /* Make a VertexFormat manually, only needed for the cubes. This is done
     * automatically by PlyLoad */
    VertexFormatBuild(&cubeMesh.fmt,
            MESH_ATTR_POSITION | MESH_ATTR_NORMAL | MESH_ATTR_TEXCOORD0);

    /* put the data in the mesh manually, for the cubes */
    cubeMesh.vBuf = cube_verts;
    cubeMesh.eBuf = cube_indices;
    cubeMesh.vBufSize = sizeof(cube_verts);
    cubeMesh.eBufSize = sizeof(cube_indices);

    /* The cube mesh is now ready to send to the GPU */
    if (MeshUpload(&cubeMesh) != MESH_UPLOAD_SUCCESS) {
        fprintf(stderr, "Failed to upload mesh!\n");
    }

    /* Much simpler now that we have the ply parser */
    if (PlyLoad(g_arena, "data/rock_0.ply", &teapotMesh) != PLY_SUCCESS) {
        fprintf(stderr, "Failed to load teapot mesh!\n");
    }
    if (MeshUpload(&teapotMesh) != MESH_UPLOAD_SUCCESS) {
        fprintf(stderr, "Failed to upload teapot mesh!\n");
    }
    /* Now that mesh data is on gpu, we can clear the arena */
    ArenaClear(g_arena);

    /* give the cubes each their own random position, velocity, and material.
     * They share the mesh, shader, and texture though */
    for (i = 0; i < CUBE_COUNT; ++i) {
        Material mat;
        float s;

        MaterialMake(&mat,
            Vec3Make(_RandRange(0.15f, 1.0f),
                     _RandRange(0.15f, 1.0f),
                     _RandRange(0.15f, 1.0f)),
            Vec3Make(_RandRange(0.3f, 1.0f),
                     _RandRange(0.3f, 1.0f),
                     _RandRange(0.3f, 1.0f)),
            _RandRange(8.0f, 128.0f),
            program,
            checkerTex.handle);

        ObjectMake(&cubeObjects[i], &cubeMesh, mat);

        cubeObjects[i].pos.x = _RandRange(-BOX_HALF_X + 1.0f,
                BOX_HALF_X - 1.0f);
        cubeObjects[i].pos.y = _RandRange(-BOX_HALF_Y + 1.0f,
                BOX_HALF_Y - 1.0f);
        cubeObjects[i].pos.z = _RandRange(-BOX_HALF_Z + 1.0f,
                BOX_HALF_Z - 1.0f);

        s = _RandRange(0.2f, 1.0f);
        cubeObjects[i].scale = Vec3Make(s, s, s);

        cubeVelocities[i] = Vec3Make(
            _RandRange(-6.0f, 6.0f),
            _RandRange(-2.0f, 10.0f),
            _RandRange(-6.0f, 6.0f));

        cubeRotSpeeds[i] = Vec3Make(
            _RandRange(-4.0f, 4.0f),
            _RandRange(-4.0f, 4.0f),
            _RandRange(-4.0f, 4.0f));
    }

    /* Make one random material for the teapot as well */
    MaterialMake(&teapotMaterial,
        Vec3Make(_RandRange(0.15f, 1.0f),
                 _RandRange(0.15f, 1.0f),
                 _RandRange(0.15f, 1.0f)),
        Vec3Make(_RandRange(0.3f, 1.0f),
                 _RandRange(0.3f, 1.0f),
                 _RandRange(0.3f, 1.0f)),
        _RandRange(8.0f, 128.0f),
        program,
        bmpTex.handle);
    /* set up the teapot object, which is stationary */
    ObjectMake(&teapotObject, &teapotMesh, teapotMaterial);
    teapotObject.pos.x = 0.0f;
    teapotObject.pos.y = 0.0f;
    teapotObject.pos.z = 0.0f;
    teapotObject.scale = Vec3Make(3.0f, 3.0f, 3.0f);

    glEnable(GL_DEPTH_TEST);

    CameraInit(&cam, (float)g_windowWidth / (float)g_windowHeight, 60.0f);
    CameraSetPosition(&cam, 0.0f, 0.0f, 55.0f);
    cam.translateFactor = 9.0f;
}

void Update(void) {
    int i;
    float halfScale;

    /* extremely simple temporary keyboard input.
     * Allows for translating the camera in the x/z plane */
    if (g_keys[VK_UP]) CameraMoveLocal(&cam, 0, 0, 1, g_dt);
    if (g_keys[VK_DOWN]) CameraMoveLocal(&cam, 0, 0, -1, g_dt);
    if (g_keys[VK_LEFT]) CameraMoveLocal(&cam, -1, 0, 0, g_dt);
    if (g_keys[VK_RIGHT]) CameraMoveLocal(&cam, 1, 0, 0, g_dt);

    /* Update each cube's state  and rebuild model matrix. */
    for (i = 0; i < CUBE_COUNT; ++i) {
        /* gravity */
        cubeVelocities[i].y += GRAVITY * g_dt;

        /* integrate position */
        cubeObjects[i].pos.x += cubeVelocities[i].x * g_dt;
        cubeObjects[i].pos.y += cubeVelocities[i].y * g_dt;
        cubeObjects[i].pos.z += cubeVelocities[i].z * g_dt;

        /* bounce off walls */
        halfScale = cubeObjects[i].scale.x * 0.5f;

        if (cubeObjects[i].pos.x - halfScale < -BOX_HALF_X) {
            cubeObjects[i].pos.x = -BOX_HALF_X + halfScale;
            cubeVelocities[i].x = -cubeVelocities[i].x * DAMPING;
        } else if (cubeObjects[i].pos.x + halfScale > BOX_HALF_X) {
            cubeObjects[i].pos.x = BOX_HALF_X - halfScale;
            cubeVelocities[i].x = -cubeVelocities[i].x * DAMPING;
        }

        if (cubeObjects[i].pos.y - halfScale < -BOX_HALF_Y) {
            cubeObjects[i].pos.y = -BOX_HALF_Y + halfScale;
            cubeVelocities[i].y = -cubeVelocities[i].y * DAMPING;
        } else if (cubeObjects[i].pos.y + halfScale > BOX_HALF_Y) {
            cubeObjects[i].pos.y = BOX_HALF_Y - halfScale;
            cubeVelocities[i].y = -cubeVelocities[i].y * DAMPING;
        }

        if (cubeObjects[i].pos.z - halfScale < -BOX_HALF_Z) {
            cubeObjects[i].pos.z = -BOX_HALF_Z + halfScale;
            cubeVelocities[i].z = -cubeVelocities[i].z * DAMPING;
        } else if (cubeObjects[i].pos.z + halfScale > BOX_HALF_Z) {
            cubeObjects[i].pos.z = BOX_HALF_Z - halfScale;
            cubeVelocities[i].z = -cubeVelocities[i].z * DAMPING;
        }

        /* spin */
        cubeObjects[i].rot.x += cubeRotSpeeds[i].x * g_dt;
        cubeObjects[i].rot.y += cubeRotSpeeds[i].y * g_dt;
        cubeObjects[i].rot.z += cubeRotSpeeds[i].z * g_dt;

        ObjectRebuildMatModel(&cubeObjects[i]);
    }

    CameraUpdate(&cam);
}

void Render(void) {
    int i;

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    vp = CameraGetVP(&cam);

    /* Right now everything uses one shader program, so we don't
     * turn it on/off through the handle in the object's material.
     * Later, when we have a scene or master renderer abstraction, it will
     * use the shader handle owned by the material. */
    glUseProgram(program);

    /* Same deal with texture. It happens to be the same for each object.
     * They look different, but that's due to the colors in the material. */
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, checkerTex.handle);
    glUniform1i(loc_u_texture, 0);

    glUniform3f(loc_u_viewPos, cam.pos.x, cam.pos.y, cam.pos.z);

    MeshBind(&cubeMesh, attrLocs);

    for (i = 0; i < CUBE_COUNT; ++i) {
        Mat4Mul(&mvp, &vp, &cubeObjects[i].matModel);

        glUniformMatrix4fv(loc_u_mvp, 1, GL_FALSE, mvp.m);
        glUniformMatrix4fv(loc_u_model, 1, GL_FALSE,
            cubeObjects[i].matModel.m);
        glUniform3f(loc_u_diffuse,
            cubeObjects[i].material.diffuse.x,
            cubeObjects[i].material.diffuse.y,
            cubeObjects[i].material.diffuse.z);
        glUniform3f(loc_u_specular,
            cubeObjects[i].material.specular.x,
            cubeObjects[i].material.specular.y,
            cubeObjects[i].material.specular.z);
        glUniform1f(loc_u_shininess, cubeObjects[i].material.shininess);

        /* Obviously this is a good candidate for instanced rendering, but
         * we're just not there yet. */
        glDrawElements(GL_TRIANGLES, cubeMesh.indexCount, GL_UNSIGNED_INT, 0);
    }

    MeshUnbind(&cubeMesh, attrLocs);

    /* Same process, but for just one teapot */

    glBindTexture(GL_TEXTURE_2D, bmpTex.handle);
    MeshBind(&teapotMesh, attrLocs);
    Mat4Mul(&mvp, &vp, &teapotObject.matModel);
    glUniformMatrix4fv(loc_u_mvp, 1, GL_FALSE, mvp.m);
    glUniformMatrix4fv(loc_u_model, 1, GL_FALSE,
        teapotObject.matModel.m);
    
    glUniform3f(loc_u_diffuse,
        teapotObject.material.diffuse.x,
        teapotObject.material.diffuse.y,
        teapotObject.material.diffuse.z);
    glUniform3f(loc_u_specular,
        teapotObject.material.specular.x,
        teapotObject.material.specular.y,
        teapotObject.material.specular.z);
    glUniform1f(loc_u_shininess, teapotObject.material.shininess);
    glDrawElements(GL_TRIANGLES, teapotMesh.indexCount, GL_UNSIGNED_INT, 0);
    
    glUseProgram(0);
}

void Shutdown(void) {
    TextureDestroy(&checkerTex);
    MeshDestroy(&cubeMesh);
    MeshDestroy(&teapotMesh);

    if (program) {
        glDeleteProgram(program);
        program = 0;
    }

    ArenaDestroy(g_arena);
}

