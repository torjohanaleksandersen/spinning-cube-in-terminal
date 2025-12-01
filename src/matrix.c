#include <stdio.h>
#include <math.h>
#include "../headers/vector.h"
#include "../headers/matrix.h"


mat4 zeroMatrix() {
    mat4 M;
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            M.m[r][c] = 0.0;
        }
    }
    return M;
}

mat4 identityMatrix() {
    mat4 I = zeroMatrix();
    for (int i = 0; i < 4; i ++) {
        I.m[i][i] = 1.0f;
    }
    return I;
}

mat4 multiplyMatrices(mat4 A, mat4 B) {
    mat4 R = zeroMatrix();
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            double sum = 0.0;
            for (int k = 0; k < 4; ++k) {
                sum += A.m[r][k] * B.m[k][c];
            }
            R.m[r][c] = sum;
        }
    }
    return R;
}

vec4 multiplyVectorByMatrix(mat4 M, vec4 v) {
    vec4 r;
    r.x = M.m[0][0]*v.x + M.m[0][1]*v.y + M.m[0][2]*v.z + M.m[0][3]*v.w;
    r.y = M.m[1][0]*v.x + M.m[1][1]*v.y + M.m[1][2]*v.z + M.m[1][3]*v.w;
    r.z = M.m[2][0]*v.x + M.m[2][1]*v.y + M.m[2][2]*v.z + M.m[2][3]*v.w;
    r.w = M.m[3][0]*v.x + M.m[3][1]*v.y + M.m[3][2]*v.z + M.m[3][3]*v.w;
    return r;
}

mat4 translationMatrix(double tx, double ty, double tz) {
    mat4 T = identityMatrix();
    T.m[0][3] = tx;
    T.m[1][3] = ty;
    T.m[2][3] = tz;
    return T;
}

mat4 scalingMatrix(double sx, double sy, double sz) {
    mat4 S = zeroMatrix();
    S.m[0][0] = sx;
    S.m[1][1] = sy;
    S.m[2][2] = sz;
    S.m[3][3] = 1.0f;
    return S;
}

mat4 X_rotationMatrix(double theta) {
    double c = cos(theta);
    double s = sin(theta);

    mat4 R = identityMatrix();
    R.m[1][1] =  c;
    R.m[1][2] = -s;
    R.m[2][1] =  s;
    R.m[2][2] =  c;
    return R;
}

mat4 Y_rotationMatrix(double theta) {
    double c = cos(theta);
    double s = sin(theta);

    mat4 R = identityMatrix();
    R.m[0][0] =  c;
    R.m[0][2] =  s;
    R.m[2][0] = -s;
    R.m[2][2] =  c;
    return R;
}

mat4 Z_rotationMatrix(double theta) {
    double c = cos(theta);
    double s = sin(theta);

    mat4 R = identityMatrix();
    R.m[0][0] =  c;
    R.m[0][1] = -s;
    R.m[1][0] =  s;
    R.m[1][1] =  c;
    return R;
}


mat4 projectionMatrix(double fov_y, double aspect, double near, double far) {
    double f = 1.0 / tan(fov_y * 0.5);
    mat4 P = zeroMatrix();

    P.m[0][0] = f / aspect;
    P.m[1][1] = f;
    P.m[2][2] = (far + near) / (near - far);
    P.m[2][3] = (2.0 * far * near) / (near - far);
    P.m[3][2] = -1.0;

    return P;
}