
#include "geometry.h"
#include "matrix.h"
#include "stl_parser.h"
#include "transform.h"

#include <stdio.h>

int main(int argc, char *argv[]) {
  printf("Matrix Main\n");
  camera_t cam = DEFAULT_CAMERA;
  cam.basis = rotate_basis_global(cam.basis, X, PI / 6);
  vector_t p = project_vector((vector_t){19, 120, 493}, cam);
  PRINT_VECTOR(p);
} /* int main() */
