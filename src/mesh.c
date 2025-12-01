#include <stdlib.h>
#include "../headers/vector.h"
#include "../headers/matrix.h"








typedef struct {
    vec3 *vertices;
    int vertexCount;

    triangle *triangles;
    int triangleCount;
} Mesh;


Mesh *createMesh(int vertexCount, int triangleCount) {
    Mesh *mesh = malloc(sizeof *mesh);
    if (!mesh) return NULL;

    mesh->vertexCount = vertexCount;
    mesh->triangleCount = triangleCount;

    mesh->vertices = malloc(sizeof(vec3) * vertexCount);
    mesh->triangles = malloc(sizeof(triangle) * triangleCount);

    return mesh;
}

void mesh_destroy(Mesh *mesh) {
    if (!mesh) return;
    free(mesh->vertices);
    free(mesh->triangles);
    free(mesh);
}