#include <stdlib.h>
#include "object3d.h"
#include "renderer.h"

typedef struct {
    Object3D **objects;
    int objectCount;
    int objectMaxCount;
} Scene;

Scene *createScene(void) {
    Scene *scene = malloc(sizeof *scene);
    if (!scene) return NULL;

    scene->objectMaxCount = 16;
    scene->objectCount = 0;
    scene->objects = malloc(sizeof(Object3D*) * scene->objectMaxCount);
    

    return scene;
}


void destroyScene(Scene *scene) {
    if (!scene) return;
    free(scene->objects);
    free(scene);
}

int addObjectToScene(Scene *scene, Object3D *obj) {
    if (scene->objectCount >= scene->objectMaxCount) return 0;

    scene->objects[scene->objectCount++] = obj;
    return 1;
}

void updateScene(Scene *scene) {}
void renderScene(Scene *scene) {}