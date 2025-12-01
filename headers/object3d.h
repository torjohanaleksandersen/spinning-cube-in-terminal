#ifndef OBJECT3D_H
#define OBJECT3D_H

#include <stdlib.h>
#include "../headers/vector.h"
#include "../headers/matrix.h"
#include "../headers/mesh.h"

typedef struct {
    vec3 position;
    vec3 rotation;
    vec3 scale;

    mat4 matrix;

    Mesh *mesh;
    int visible;
} Object3D;


Object3D *createObject3D(Mesh *mesh);

void updateObject3DMatrices(Object3D *obj);

#endif