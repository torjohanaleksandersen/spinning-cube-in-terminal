
#ifndef SCENE_H
#define SCENE_H
#include "object3d.h"

typedef struct {
    Object3D **objects;
    int objectCount;
    int objectMaxCount;
} Scene;

Scene *createScene(void);
void   destroyScene(Scene *scene);

int    addObjectToScene(Scene *scene, Object3D *obj);
void   updateScene(Scene *scene);
void   renderScene(Scene *scene);

#endif