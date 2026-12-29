#include <stdio.h>
#include <stdlib.h>
#include <threads.h>

#include "geometry.h"
#include "math_util.h"
#include "renderer.h"
#include "stl_parser.h"
#include "transform.h"
#include "colors.h"

#define WIDTH (1920)
#define HEIGHT (1080)
int main(int argc, char *argv[]) {
  printf("Initializing renderer, resolution: %d x %d\n", WIDTH, HEIGHT);
  renderer_init(WIDTH, HEIGHT);

  model_t suzanne = parse_stl("assets/suzanne.stl");
  camera_t cam = DEFAULT_CAMERA;
  cam.basis = rotate_basis_relative(cam.basis, X, -PI / 2);
  cam.basis = rotate_basis_relative(cam.basis, Y, PI);
  cam.position.y = -10;

  int frame_counter = 0;
  draw_model(suzanne, cam);
  draw_axis(DEFAULT_BASIS.x, cam, X_AXIS_COLOR);
  draw_axis(DEFAULT_BASIS.y, cam, Y_AXIS_COLOR);
  draw_axis(DEFAULT_BASIS.z, cam, Z_AXIS_COLOR);
  draw_border(WHITE);
  while (frame_counter < 1) {
    draw_frame();
    printf("Drew frame %d\n", frame_counter);
    frame_counter++;
  }

  free(suzanne.triangles);
  renderer_quit();
} /* int main() */
