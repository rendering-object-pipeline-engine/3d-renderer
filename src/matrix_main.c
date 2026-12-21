
#include "geometry.h"
#include "matrix.h"
#include "transform.h"
#include "stl_parser.h"

#include <stdio.h>

int main(int argc, char *argv[]) {
  printf("Matrix Main\n");
  camera_t cam = DEFAULT_CAMERA;
  point_t p = project_point((point_t){10,10,10}, cam);
  PRINT_POINT(p);
}
