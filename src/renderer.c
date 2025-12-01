#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <stdlib.h>

#include "../headers/renderer.h"
#include "../headers/vector.h"
#include "../headers/matrix.h"
#include "../headers/config.h"
#include "../headers/functions.h"
#include "../headers/mesh.h"
#include "../headers/object3d.h"


struct Camera {
    vec3 position;
    vec3 rotation;
    vec3 direction;
    vec3 up;
    vec3 right;
    double near;
    double far;
};

struct Camera camera; 

int initCamera(void) {

    vec3 position = {0.0f, 0.0f, 0.0f};
    vec3 rotation = {0.0f, 0.0f, 0.0f};
    vec3 direction = {0.0f, 0.0f, 1.0f};
    vec3 up = {0.0f, 1.0f, 0.0f};
    vec3 right = {1.0f, 0.0f, 0.0f};
    double near = 1.0f;

    camera.position = position;
    camera.rotation = rotation;
    camera.direction = normalizeVector(direction);
    camera.up = up;
    camera.right = right;
    camera.near = near;

    return 1;
}

int screenMatrix[SCREEN_WIDTH][SCREEN_HEIGHT];
char shades[] = " .:-=+*#%@";

float depthBuffer[SCREEN_WIDTH][SCREEN_HEIGHT];



int resetScreen(void) {
    for (int i = 0; i < SCREEN_WIDTH; i ++) {
        for (int j = 0; j < SCREEN_HEIGHT; j ++) {
            depthBuffer[i][j]  = 1e9f;
            screenMatrix[i][j] = 0;
        }
    }

    return 1;
}

proj2d projectVertex(vec3 vertex, float *depth) {
    vec3 v;
    v.x = vertex.x - camera.position.x;
    v.y = vertex.y - camera.position.y;
    v.z = vertex.z - camera.position.z;

    double dotted = dotVectors(v, camera.direction);
    *depth = (float)dotted;

    vec3 P_proj = addVectors(
        camera.position,
        multiplyScalar(v, (camera.near / dotted))
    );

    vec3 planeOrigin = addVectors(
        camera.position,
        multiplyScalar(camera.direction, camera.near)
    );

    double xl = dotVectors(subVectors(P_proj, planeOrigin), camera.right);
    double yl = dotVectors(subVectors(P_proj, planeOrigin), camera.up);

    double scaleX = 50.0;
    double scaleY = 25.0;

    int x = (int)(SCREEN_WIDTH  / 2 + xl * scaleX);
    int y = (int)(SCREEN_HEIGHT / 2 - yl * scaleY);

    proj2d p = { x, y };

    return p;
}

void drawLine(proj2d p0, proj2d p1, int material, float depth) {
    int dx = p1.x - p0.x;
    int dy = p1.y - p0.y;

    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    if (steps == 0) {
        int x = p0.x;
        int y = p0.y;
        if (x >= 0 && x < SCREEN_WIDTH &&
            y >= 0 && y < SCREEN_HEIGHT) {

            if (depth < depthBuffer[x][y]) {
                depthBuffer[x][y]  = depth;
                screenMatrix[x][y] = material;
            }
        }
        return;
    }

    float x = (float)p0.x;
    float y = (float)p0.y;
    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;

    for (int i = 0; i <= steps; ++i) {
        int xi = (int)lroundf(x);
        int yi = (int)lroundf(y);

        if (xi >= 0 && xi < SCREEN_WIDTH &&
            yi >= 0 && yi < SCREEN_HEIGHT) {

            if (depth < depthBuffer[xi][yi]) {
                depthBuffer[xi][yi]  = depth;
                screenMatrix[xi][yi] = material;
            }
        }

        x += xInc;
        y += yInc;
    }
}

void fillTriangle(proj2d p0, proj2d p1, proj2d p2, int material, float depth) {
    int minX = min_int(p0.x, min_int(p1.x, p2.x));
    int maxX = max_int(p0.x, max_int(p1.x, p2.x));
    int minY = min_int(p0.y, min_int(p1.y, p2.y));
    int maxY = max_int(p0.y, max_int(p1.y, p2.y));

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            if (x < 0 || x >= SCREEN_WIDTH ||
                y < 0 || y >= SCREEN_HEIGHT) continue;

            if (xyInsideTriangle(x, y, p0, p1, p2)) {
                if (depth < depthBuffer[x][y]) {
                    depthBuffer[x][y]  = depth;
                    screenMatrix[x][y] = material;
                }
            }
        }
    }
}


void renderObject(const Object3D *obj) {

    if (!obj->visible || !obj->mesh) return;

    Mesh *mesh = obj->mesh;

    proj2d projected[mesh->vertexCount];

    float  depths[mesh->vertexCount];

    for (int i = 0; i < mesh->vertexCount; ++i) {
        vec3 local3 = mesh->vertices[i];
        vec4 local4 = { local3.x, local3.y, local3.z, 1.0f };
        vec4 world4 = multiplyVectorByMatrix(obj->matrix, local4);
        vec3 world3 = { world4.x, world4.y, world4.z };

        projected[i] = projectVertex(world3, &depths[i]);
    }

    for (int j = 0; j < mesh->triangleCount; j ++) {
        triangle t = mesh->triangles[j];

        proj2d p0 = projected[t.a];
        proj2d p1 = projected[t.b];
        proj2d p2 = projected[t.c];

        float depth = (depths[t.a] + depths[t.b] + depths[t.c]) / 3.0f;

        drawLine(p0, p1, t.material, depth);
        drawLine(p1, p2, t.material, depth);
        drawLine(p2, p0, t.material, depth);

        fillTriangle(p0, p1, p2, t.material, depth);
    }
}


void render(void) {
    char screenBuffer[SCREEN_HEIGHT * SCREEN_WIDTH + SCREEN_HEIGHT + 1];

    int bufferIndex = 0;
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            int n = screenMatrix[x][y];
            screenBuffer[bufferIndex++] = shades[n];
        }
        screenBuffer[bufferIndex++] = '\n';
    }


    screenBuffer[bufferIndex] = '\0';

    printf("\033[H");
    printf("%s", screenBuffer);
}

