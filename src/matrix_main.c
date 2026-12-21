
#include "geometry.h"
#include "matrix.h"
#include "stl_parser.h"

#include <stdio.h>

int main(int argc, char *argv[]) {
  printf("Matrix Main\n");
  parse_stl("assets/suzanne.stl");
}
