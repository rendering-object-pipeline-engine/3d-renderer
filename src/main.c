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
#define TIME_START(name)                                                       \
  ({                                                                         \
    struct timespec _start_##name##_ts;                                        \
    timespec_get(&_start_##name##_ts, TIME_UTC);
#define TIME_END(name)                                                         \
  struct timespec _end_##name##_ts;                                            \
  timespec_get(&_end_##name##_ts, TIME_UTC);                                   \
  size_t _s_##name##_ms = (uint64_t)_start_##name##_ts.tv_sec * 1000ULL        \
                          + (uint64_t)_start_##name##_ts.tv_nsec / 1000000ULL; \
  size_t _e_##name##_ms = (uint64_t)_end_##name##_ts.tv_sec * 1000ULL          \
                          + (uint64_t)_end_##name##_ts.tv_nsec / 1000000ULL;   \
  size_t _dur_##name = _e_##name##_ms - _s_##name##_ms;                        \
  printf("TASK %s took %zd ms\n", #name, _dur_##name);                         \
  _dur_##name;                                                                 \
  })

int main(int argc, char *argv[]) {
  printf("Initializing renderer, resolution: %d x %d\n", WIDTH, HEIGHT);
  renderer_init(WIDTH, HEIGHT);

  model_t suzanne = parse_stl("assets/suzanne.stl");
  camera_t cam = DEFAULT_CAMERA;
  cam.basis = rotate_basis_relative(cam.basis, X, -PI / 2);
  cam.basis = rotate_basis_relative(cam.basis, Y, PI);
  cam.position.y = -10;

  int frame_counter = 0;

  size_t max_frames = 500;
  size_t dur = TIME_START(dur);
  while (frame_counter < max_frames) {
    draw_model(suzanne, &cam);
    draw_axis(DEFAULT_BASIS.x, &cam, X_AXIS_COLOR);
    draw_axis(DEFAULT_BASIS.y, &cam, Y_AXIS_COLOR);
    draw_axis(DEFAULT_BASIS.z, &cam, Z_AXIS_COLOR);
    draw_border(WHITE);
    draw_frame();
    frame_counter++;
  }
  TIME_END(dur);

  printf("Averaged %.2lf fps\n", max_frames / (dur * 0.001));

  free(suzanne.triangles);
  renderer_quit();
} /* int main() */
