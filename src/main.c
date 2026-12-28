#include <stdio.h>
#include <threads.h>

#include "geometry.h"
#include "renderer.h"
#include "stl_parser.h"

#define WIDTH (1920)
#define HEIGHT (1080)
int main(int argc, char *argv[]) {
  printf("Initializing renderer, resolution: %d x %d\n", WIDTH, HEIGHT);
  renderer_init(WIDTH, HEIGHT);

  model_t suzanne = parse_stl("assets/suzanne.stl");
  camera_t cam = DEFAULT_CAMERA;
  cam.position.z = -20;

  int frame_counter = 0;
  draw_model(suzanne, cam);
  while (frame_counter < 500) {
    draw_frame();
    printf("Drew frame %d\n", frame_counter);
    frame_counter++;
  }

  renderer_quit();
} /* int main() */
