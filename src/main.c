#include <stdio.h>
#include <threads.h>

#include "geometry.h"
#include "math_util.h"
#include "renderer.h"
#include "stl_parser.h"
#include "transform.h"

#define WIDTH (1920)
#define HEIGHT (1080)
int main(int argc, char *argv[]) {
  printf("Initializing renderer, resolution: %d x %d\n", WIDTH, HEIGHT);
  renderer_init(WIDTH, HEIGHT);

  model_t suzanne = parse_stl("assets/suzanne.stl");
  camera_t cam = DEFAULT_CAMERA;
  // cam.basis = rotate_basis(cam.basis, Y, PI / 2, 0);
  cam.position.z = -7.5;

  int frame_counter = 0;
  draw_model(suzanne, cam);
  while (frame_counter < 500) {
    draw_frame();
    printf("Drew frame %d\n", frame_counter);
    frame_counter++;
  }

  renderer_quit();
} /* int main() */
