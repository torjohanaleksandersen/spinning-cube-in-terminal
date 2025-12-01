#ifndef MATRIX_H
#define MATRIX_H

typedef struct {
    double  m[4][4];
} mat4;

mat4 zeroMatrix();
mat4 identityMatrix();
mat4 multiplyMatrices(mat4 A, mat4 B);
vec4 multiplyVectorByMatrix(mat4 M, vec4 v);
mat4 translationMatrix(double tx, double ty, double tz);
mat4 scalingMatrix(double sx, double sy, double sz);
mat4 Y_rotationMatrix(double theta);
mat4 X_rotationMatrix(double theta);
mat4 Y_rotationMatrix(double theta);
mat4 Z_rotationMatrix(double theta);
mat4 projectionMatrix(double fov_y, double aspect, double near, double far);

#endif