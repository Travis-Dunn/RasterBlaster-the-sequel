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

#include <stdlib.h>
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
static GLint loc_a_position;
static GLint loc_a_normal;
static GLint loc_a_texCoord;
static GLint loc_u_mvp;
static GLint loc_u_model;
static GLint loc_u_diffuse;
static GLint loc_u_specular;
static GLint loc_u_shininess;
static GLint loc_u_viewPos;
static GLint loc_u_texture;
static Mat4 mvp;
static Camera cam;
static Mat4 vp;
static Mesh cubeMesh;
static Object cubeObjects[CUBE_COUNT];
static Vec3 cubeVelocities[CUBE_COUNT];
static Vec3 cubeRotSpeeds[CUBE_COUNT];
static Texture checkerTex;

/* returns a float in [lo, hi] */
static float RandRange(float lo, float hi) {
    return lo + (float)rand() / (float)RAND_MAX * (hi - lo);
}

void Init(void) {
    int i;

    g_arena = ArenaCreate(1024 * 64);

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

    srand((unsigned int)time(NULL));

    if (!(program = ShaderCreateProgram(vertSrc, fragSrc))) {
        fprintf(stderr, "Failed to create shader program!\n");
    }

    loc_a_position = glGetAttribLocation(program, "a_position");
    loc_a_normal = glGetAttribLocation(program, "a_normal");
    loc_a_texCoord = glGetAttribLocation(program, "a_texCoord");
    loc_u_mvp = glGetUniformLocation(program, "u_mvp");
    loc_u_model = glGetUniformLocation(program, "u_model");
    loc_u_diffuse = glGetUniformLocation(program, "u_diffuse");
    loc_u_specular = glGetUniformLocation(program, "u_specular");
    loc_u_shininess = glGetUniformLocation(program, "u_shininess");
    loc_u_viewPos = glGetUniformLocation(program, "u_viewPos");
    loc_u_texture = glGetUniformLocation(program, "u_texture");

    unsigned char white[4] = { 255, 255, 255, 255 };
    unsigned char black[4] = { 40, 40, 40, 255 };
    checkerTex = TextureMakeCheckerboard(64, 64, 16, white, black);

    cubeMesh.vBuf = cube_verts;
    cubeMesh.eBuf = cube_indices;
    cubeMesh.vBufSize = sizeof(cube_verts);
    cubeMesh.eBufSize = sizeof(cube_indices);

    if (MeshUpload(&cubeMesh) != MESH_UPLOAD_SUCCESS) {
        fprintf(stderr, "Failed to upload mesh!\n");
    }

    for (i = 0; i < CUBE_COUNT; ++i) {
        Material mat;
        float s;

        MaterialMake(&mat,
            Vec3Make(RandRange(0.15f, 1.0f),
                     RandRange(0.15f, 1.0f),
                     RandRange(0.15f, 1.0f)),
            Vec3Make(RandRange(0.3f, 1.0f),
                     RandRange(0.3f, 1.0f),
                     RandRange(0.3f, 1.0f)),
            RandRange(8.0f, 128.0f),
            program,
            checkerTex.handle);

        ObjectMake(&cubeObjects[i], &cubeMesh, mat);

        cubeObjects[i].pos.x = RandRange(-BOX_HALF_X + 1.0f, BOX_HALF_X - 1.0f);
        cubeObjects[i].pos.y = RandRange(-BOX_HALF_Y + 1.0f, BOX_HALF_Y - 1.0f);
        cubeObjects[i].pos.z = RandRange(-BOX_HALF_Z + 1.0f, BOX_HALF_Z - 1.0f);

        s = RandRange(0.2f, 1.0f);
        cubeObjects[i].scale = Vec3Make(s, s, s);

        cubeVelocities[i] = Vec3Make(
            RandRange(-6.0f, 6.0f),
            RandRange(-2.0f, 10.0f),
            RandRange(-6.0f, 6.0f));

        cubeRotSpeeds[i] = Vec3Make(
            RandRange(-4.0f, 4.0f),
            RandRange(-4.0f, 4.0f),
            RandRange(-4.0f, 4.0f));
    }

    glEnable(GL_DEPTH_TEST);

    CameraInit(&cam, (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT, 60.0f);
    CameraSetPosition(&cam, 0.0f, 0.0f, 55.0f);
    cam.translateFactor = 9.0f;
}

void Update(void) {
    int i;
    float halfScale;

    if (keys[VK_UP]) CameraMoveLocal(&cam, 0, 0, 1, g_dt);
    if (keys[VK_DOWN]) CameraMoveLocal(&cam, 0, 0, -1, g_dt);
    if (keys[VK_LEFT]) CameraMoveLocal(&cam, -1, 0, 0, g_dt);
    if (keys[VK_RIGHT]) CameraMoveLocal(&cam, 1, 0, 0, g_dt);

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

    glUseProgram(program);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, checkerTex.handle);
    glUniform1i(loc_u_texture, 0);

    /* bind the shared mesh once */
    glBindBuffer(GL_ARRAY_BUFFER, cubeMesh.vBufHandle);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeMesh.eBufHandle);

    glEnableVertexAttribArray(loc_a_position);
    glVertexAttribPointer(loc_a_position, 3, GL_FLOAT, GL_FALSE,
        8 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(loc_a_normal);
    glVertexAttribPointer(loc_a_normal, 3, GL_FLOAT, GL_FALSE,
        8 * sizeof(float), (void*)(3 * sizeof(float)));

    glEnableVertexAttribArray(loc_a_texCoord);
    glVertexAttribPointer(loc_a_texCoord, 2, GL_FLOAT, GL_FALSE,
        8 * sizeof(float), (void*)(6 * sizeof(float)));

    glUniform3f(loc_u_viewPos, cam.pos.x, cam.pos.y, cam.pos.z);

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

        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    }

    glDisableVertexAttribArray(loc_a_position);
    glDisableVertexAttribArray(loc_a_normal);
    glDisableVertexAttribArray(loc_a_texCoord);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glUseProgram(0);
}

void Shutdown(void) {
    TextureDestroy(&checkerTex);

    if (cubeMesh.vBufHandle) {
        glDeleteBuffers(1, &cubeMesh.vBufHandle);
        cubeMesh.vBufHandle = 0;
    }
    if (cubeMesh.eBufHandle) {
        glDeleteBuffers(1, &cubeMesh.eBufHandle);
        cubeMesh.eBufHandle = 0;
    }
    if (program) {
        glDeleteProgram(program);
        program = 0;
    }

    ArenaDestroy(g_arena);
}
