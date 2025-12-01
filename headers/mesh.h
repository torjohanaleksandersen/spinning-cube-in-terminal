#ifndef MESH_H
#define MESH_H

#include <stdlib.h>
#include "./vector.h"
#include "./matrix.h"

typedef struct {
    vec3 *vertices;
    int vertexCount;

    triangle *triangles;
    int triangleCount;
} Mesh;

Mesh *createMesh(int vertexCount, int triangleCount);
void mesh_destroy(Mesh *mesh);

#endif