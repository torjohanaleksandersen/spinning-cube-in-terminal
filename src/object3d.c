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


Object3D *createObject3D(Mesh *mesh) {
    Object3D *obj = malloc(sizeof *obj);
    if (!obj) return NULL;

    obj->position = (vec3){0,0,0};
    obj->rotation = (vec3){0,0,0};
    obj->scale    = (vec3){1,1,1};

    obj->matrix = identityMatrix();

    obj->mesh = mesh;
    obj->visible = 1;

    return obj;
}

void updateObject3DMatrices(Object3D *obj) {
    vec3 rot = obj->rotation;
    mat4 Rx = X_rotationMatrix(rot.x);
    mat4 Ry = Y_rotationMatrix(rot.y);
    mat4 Rz = X_rotationMatrix(rot.z);
    mat4 R = multiplyMatrices(Rx, multiplyMatrices(Ry, Rz));

    vec3 pos = obj->position;
    mat4 T = translationMatrix(pos.x, pos.y, pos.z);

    vec3 scale = obj->scale;
    mat4 S = scalingMatrix(scale.x, scale.y, scale.z);

    obj->matrix = multiplyMatrices(T, multiplyMatrices(R, S));
}