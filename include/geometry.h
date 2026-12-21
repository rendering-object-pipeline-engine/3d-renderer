#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <stdint.h>

#define DIMENSIONS (4)
#define PI (3.14159265358979323846)
#define ABS(n) (n == 0 ? 0 : (n > 0 ? 1 : -1))
#define MAX(a, b) (a > b ? a : b)
#define MIN(a, b) (a < b ? a : b)
#define DEG_TO_RAD(d) (d * (180 / PI))
#define RAD_TO_DEG(d) (d * (PI / 180))
#define PRINT_POINT(p) {printf("(%5.2lf, %5.2lf, %5.2lf)\n", \
                               (p).x, (p).y, (p).z);}
#define PRINT_VEC(v) {printf("<%5.2lf, %5.2lf, %5.2lf>\n", \
                               (v).x, (v).y, (v).z);}
#define PRINT_COLOR(c) {printf("Color(r:%d, g:%d, b:%d)\n", \
                               (c).r, (c).g, (c).b);}
#define PRINT_TRIANGLE(t) {printf("Triangle\n"); \
                           PRINT_POINT((t).points[0]) \
                           PRINT_POINT((t).points[1]) \
                           PRINT_POINT((t).points[2]) \
                           PRINT_COLOR((t).color)}
#define PRINT_BASIS(b) {printf("Basis: {\n"); \
                               printf("|%5.2lf, %5.2lf, %5.2lf|\n", \
                               (b).x.x, (b).y.x, (b).z.x); \
                               printf("|%5.2lf, %5.2lf, %5.2lf|\n", \
                               (b).x.y, (b).y.y, (b).z.y); \
                               printf("|%5.2lf, %5.2lf, %5.2lf|\n", \
                               (b).x.z, (b).y.z, (b).z.z); \
                               printf("}\n");}
#define DEFAULT_BASIS ((basis_t){ \
                        .x = (point_t){.x = 1}, \
                        .y = (point_t){.y = 1}, \
                        .z = (point_t){.z = 1}, \
                        })
#define DEFAULT_CAMERA ((camera_t){ \
                          .basis = DEFAULT_BASIS, \
                          .position = (point_t){0,0,0}, \
                          .focal_length = 1, \
                          .screen_width = 1920, \
                          .screen_height = 1080, \
                          .h_fov = DEG_TO_RAD(90) \
                        })
#define IS_VALID_TRI(t) (!((t.normal.x == 0) && \
                          (t.normal.y == 0) && \
                          (t.normal.z == 0)))
#define IS_VALID_MOD(m) (m.triangle_cnt != 0)


typedef struct {
  unsigned char r;
  unsigned char g;
  unsigned char b;
} color_t;

typedef struct {
  double x;
  double y;
  double z;
} point_t;

typedef struct {
  point_t points[3];
  color_t color;
  point_t normal;
} triangle_t;

typedef struct {
  uint32_t triangle_cnt;
  triangle_t *triangles;
} model_t;



/*
 * This represents an orthagonal basis for a volume
 * for example, the traditional xyz plane is <1,0,0>, <0,1,0>, <0,0,1>
 * This will let us do some magic stuff with the camera plane to change
 * coordinate systems
 *
 * keep this orthonormal, aka the magnitude of all of the vecs are 1
 */

typedef struct {
  point_t x;
  point_t y;
  point_t z;
} basis_t;

typedef struct{
  basis_t basis;
  point_t position;
  double focal_length;
  unsigned int screen_width;
  unsigned int screen_height;
  double h_fov;
} camera_t;


typedef enum {
  X,
  Y,
  Z,
  T, // T is for wierd transform bs, it's not that real, it can't hurt you
  AXIS_CNT,
} axis_t;

#define IS_VALID_AXIS(a) ((a >= 0) && (a < T))

#endif // !GEOMETRY_H
