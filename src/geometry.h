#ifndef MATHS_PRO_GEOMETRY_H
#define MATHS_PRO_GEOMETRY_H
typedef struct { double x,y,z; } Vec3;
double det3(Vec3 a,Vec3 b,Vec3 c);
int solve3(Vec3 a,Vec3 b,Vec3 c,Vec3 target,double out[3]);
int coplanar(Vec3 a,Vec3 b,Vec3 c,Vec3 d);
int line_relation(Vec3 p,Vec3 u,Vec3 q,Vec3 v,Vec3*intersection,double*s,double*t);
#endif
