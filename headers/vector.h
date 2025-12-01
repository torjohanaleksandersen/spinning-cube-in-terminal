
#ifndef VECTOR_H
#define VECTOR_H

typedef struct {
    int x, y;
} proj2d;

typedef struct {
    int a, b, c;
    int material;
} triangle;

typedef struct {
    double x, y, z;
} vec3;

typedef struct {
    double x, y, z, w;
} vec4;


vec3 addVectors(vec3 v, vec3 u);
vec3 subVectors(vec3 v, vec3 u);
vec3 multiplyVectors(vec3 v, vec3 u);
vec3 multiplyScalar(vec3 v, double t);
double dotVectors(vec3 v, vec3 u);
double getMagnitude(vec3 v);
vec3 normalizeVector(vec3 v);
int xyInsideTriangle(int x, int y, proj2d p0, proj2d p1, proj2d p2);


#endif