#ifndef RENDERER_H
#define RENDERER_H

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

// expose the functions main.c should be able to call
void render(void);
int resetScreen(void);
int initCamera(void);

proj2d projectVertex(vec3 vertex, float *depth);


void renderObject(const Object3D *obj);
void drawLine(proj2d p0, proj2d p1, int material, float depth);
void fillTriangle(proj2d p0, proj2d p1, proj2d p2, int material, float depth);


#endif
