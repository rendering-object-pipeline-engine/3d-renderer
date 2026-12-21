
#include "geometry.h"
#include "matrix.h"
#include "stl_parser.h"
#include "transform.h"

#include <stdio.h>

int main(int argc, char *argv[]) {
  printf("Matrix Main\n");
  camera_t cam = DEFAULT_CAMERA;
  vector_t p = project_vector((vector_t){10, 10, 10}, cam);
  PRINT_VECTOR(p);
}
