#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <threads.h>
#include <time.h>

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

  struct timespec start;
  struct timespec end;
  size_t max_frames = 500;
  timespec_get(&start, TIME_UTC);
  while (frame_counter < max_frames) {
    draw_model(suzanne, &cam);
    draw_axis(DEFAULT_BASIS.x, &cam, X_AXIS_COLOR);
    draw_axis(DEFAULT_BASIS.y, &cam, Y_AXIS_COLOR);
    draw_axis(DEFAULT_BASIS.z, &cam, Z_AXIS_COLOR);
    draw_border(WHITE);
    draw_frame();
    printf("Drew frame %d\n", frame_counter);
    frame_counter++;
  }
  timespec_get(&end, TIME_UTC);
  size_t s_ms =
      (uint64_t)start.tv_sec * 1000ULL + (uint64_t)start.tv_nsec / 1000000ULL;
  size_t e_ms =
      (uint64_t)end.tv_sec * 1000ULL + (uint64_t)end.tv_nsec / 1000000ULL;
  size_t d = e_ms - s_ms;
  printf("drew %zd frames in %zd ms for %.2lf fps\n",
         max_frames,
         d,
         (double)(max_frames) / (d * 0.001));

  free(suzanne.triangles);
  renderer_quit();
} /* int main() */
