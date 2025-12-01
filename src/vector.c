#include <math.h>
#include "../headers/vector.h"


vec3 addVectors(vec3 v, vec3 u) {
    vec3 result;
    result.x = v.x + u.x;
    result.y = v.y + u.y;
    result.z = v.z + u.z;
    return result;
}

vec3 subVectors(vec3 v, vec3 u) {
    vec3 result;
    result.x = v.x - u.x;
    result.y = v.y - u.y;
    result.z = v.z - u.z;
    return result;
}

vec3 multiplyVectors(vec3 v, vec3 u) {
    vec3 result;
    result.x = v.x * u.x;
    result.y = v.y * u.y;
    result.z = v.z * u.z;
    return result;
}


vec3 multiplyScalar(vec3 v, double t) {
    vec3 result;
    result.x = v.x * t;
    result.y = v.y * t;
    result.z = v.z * t;
    return result;
}

double dotVectors(vec3 v, vec3 u) {
    double result = 0.0f;
    result += (v.x * u.x);
    result += (v.y * u.y);
    result += (v.z * u.z);
    return result;
}

double getMagnitude(vec3 v) {
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

vec3 normalizeVector(vec3 v) {
    double magnitude = getMagnitude(v);
    return multiplyScalar(v, 1 / magnitude);
}


int xyInsideTriangle(int x, int y, proj2d p0, proj2d p1, proj2d p2) {
    vec3 A = {p0.x, p0.y, 0};
    vec3 B = {p1.x, p1.y, 0};
    vec3 C = {p2.x, p2.y, 0};
    vec3 P = {x, y, 0};


    vec3 v0 = subVectors(B, A);
    vec3 v1 = subVectors(C, A);
    vec3 v2 = subVectors(P, A);

    double dot00 = dotVectors(v0,v0);
    double dot01 = dotVectors(v0,v1);
    double dot11 = dotVectors(v1,v1);
    double dot20 = dotVectors(v2,v0);
    double dot21 = dotVectors(v2,v1);

    double denom = dot00*dot11 - dot01*dot01;

    double beta = (dot11*dot20 - dot01*dot21) / denom;
    double gamma = (dot00*dot21 - dot01*dot20) / denom;
    double alpha = 1 - beta - gamma;

    if (alpha >= 0 && beta >= 0 && gamma >= 0) return 1;
    return 0;

}