#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <stdlib.h>
#include <conio.h>

#include "vector.h"
#include "functions.h"
#include "renderer.h"
#include "config.h"
#include "mesh.h"
#include "object3d.h"
#include "scene.h"

#define DELTA_TIME 0.1E6

Scene *scene;






float t = 0;

int gameStep() {
    resetScreen();

    for (int i = 0; i < scene->objectCount; i++) {
        Object3D *obj = scene->objects[i];

        obj->rotation.x -= 0.1f;
        obj->rotation.y += 0.1f;
        obj->rotation.z += 0.1f;



        updateObject3DMatrices(obj);
        renderObject(obj);
    }



    render();

    return 0;
}


int main() {
    printf("\033[?25l"); //hide cursor
    printf("\n");

    scene = createScene();





    // Create a cube mesh instead of a quad
    Mesh *mesh = createMesh(8, 12);
    if (!mesh) {
        // handle error
    }

    // Half-size of the cube (so total size = 4 units)
    float h = 2.0f;

    // 8 corners of the cube in local/model space
    // z- = back, z+ = front
    mesh->vertices[0] = (vec3){ -h, -h, -h }; // 0 back-bottom-left
    mesh->vertices[1] = (vec3){  h, -h, -h }; // 1 back-bottom-right
    mesh->vertices[2] = (vec3){  h,  h, -h }; // 2 back-top-right
    mesh->vertices[3] = (vec3){ -h,  h, -h }; // 3 back-top-left

    mesh->vertices[4] = (vec3){ -h, -h,  h }; // 4 front-bottom-left
    mesh->vertices[5] = (vec3){  h, -h,  h }; // 5 front-bottom-right
    mesh->vertices[6] = (vec3){  h,  h,  h }; // 6 front-top-right
    mesh->vertices[7] = (vec3){ -h,  h,  h }; // 7 front-top-left

    // Back face (0,1,2,3)
    mesh->triangles[0]  = (triangle){ 0, 1, 2, 1 };
    mesh->triangles[1]  = (triangle){ 0, 2, 3, 1 };

    // Front face (4,5,6,7)
    mesh->triangles[2]  = (triangle){ 4, 5, 6, 1 };
    mesh->triangles[3]  = (triangle){ 4, 6, 7, 1 };

    // Left face (0,3,7,4)
    mesh->triangles[4]  = (triangle){ 0, 3, 7, 5};
    mesh->triangles[5]  = (triangle){ 0, 7, 4, 5};

    // Right face (1,2,6,5)
    mesh->triangles[6]  = (triangle){ 1, 2, 6, 5};
    mesh->triangles[7]  = (triangle){ 1, 6, 5, 5};

    // Bottom face (0,1,5,4)
    mesh->triangles[8]  = (triangle){ 0, 1, 5, 7};
    mesh->triangles[9]  = (triangle){ 0, 5, 4, 7};

    // Top face (3,2,6,7)
    mesh->triangles[10] = (triangle){ 3, 2, 6, 7};
    mesh->triangles[11] = (triangle){ 3, 6, 7, 7};

    // Create the object and place it in front of the camera
    Object3D *obj = createObject3D(mesh);
    obj->position = (vec3){ 0.0f, 0.0f, 10.0f };







    addObjectToScene(scene, obj);


    int screenReady = resetScreen();
    int cameraReady = initCamera();
    while (screenReady != 1 && cameraReady != 1) {};

    while (1) {
        if (_kbhit()) {
            int ch = _getch();
            if (ch == 27) break; //ESC
        }

        gameStep();
        usleep(DELTA_TIME);
    }

    return 0;
}