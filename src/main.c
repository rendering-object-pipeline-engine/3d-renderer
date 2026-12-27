#include <stdio.h>
#include <threads.h>

#include "renderer.h"

#define WIDTH (640)
#define HEIGHT (360)
int main(int argc, char *argv[]) {
  printf("Initializing renderer, resolution: %d x %d\n", WIDTH, HEIGHT);
  renderer_init(WIDTH, HEIGHT);

  int frame_counter = 0;
  while (1) {
    draw_frame();
    printf("Drew frame %d\n", frame_counter++);
  }

  renderer_quit();
} /* int main() */
