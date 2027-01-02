#include "renderer.h"
#include "geometry.h"
#include "math_util.h"
#include "matrix.h"
#include "transform.h"
#include "colors.h"
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <assert.h>
#include <float.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define ASSERT(cond, msg)                                                      \
  {                                                                            \
    if (!cond) {                                                               \
      fprintf(stderr, "ERR ASSERT FAILED: %s\n", (msg));                       \
      assert(cond);                                                            \
    }                                                                          \
  }

color_t **g_screen;
double **g_z_buf;

struct {
  unsigned int screen_width;
  unsigned int screen_height;
  char initialized;
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *main_texture;
} g_config;

void sdl_init(unsigned int screen_width, unsigned int screen_height);

/*
 * This function is the main initializer for the renderer
 * The screen_width and screen_height are fairly self explanatory
 *
 * asserts succesfull memory allocation
 * returns nothing
 */

void renderer_init(unsigned int screen_width, unsigned int screen_height) {
  ASSERT(!g_config.initialized, "Renderer was already initialized");
  ASSERT(screen_width, "screen_width must be greater than 0");
  ASSERT(screen_height, "screen_height must be greater than 0");

  void *allocation = malloc(2 * screen_height * sizeof(void *)
                            + screen_height
                                  * screen_width
                                  * (sizeof(color_t) + sizeof(double)));
  ASSERT(allocation, "memory allocation at renderer init failed");
  color_t **screen_alloc = (color_t **)(allocation);
  double **z_buf_alloc =
      (double **)(((size_t)(allocation))
                  + screen_height * sizeof(void *)
                  + screen_height * screen_width * sizeof(color_t));

  for (unsigned int i = 0; i < screen_height; i++) {
    screen_alloc[i] = (color_t *)(((size_t)(screen_alloc))
                                  + screen_height * sizeof(void *)
                                  + i * sizeof(color_t) * screen_width);

    z_buf_alloc[i] = (double *)(((size_t)(z_buf_alloc))
                                + screen_height * sizeof(void *)
                                + i * sizeof(double) * screen_width);
  }
  g_screen = screen_alloc;
  g_z_buf = z_buf_alloc;

  g_config.screen_width = screen_width;
  g_config.screen_height = screen_height;
  g_config.initialized = 1;

  sdl_init(screen_width, screen_height);
  clear_screen();
} /* void renderer_init() */

/*
 * This function will initialize the window and renderer for sdl
 * returns nothing
 */

void sdl_init(unsigned int screen_width, unsigned int screen_height) {
  ASSERT(!g_config.window, "SDL window was not NULL at initialization");
  ASSERT(!g_config.renderer, "SDL renderer was not NULL at initialization");

  SDL_Init(SDL_INIT_VIDEO);

  g_config.window = SDL_CreateWindow("Renderer",
                                     screen_width,
                                     screen_height,
                                     SDL_WINDOW_RESIZABLE);
  g_config.renderer = SDL_CreateRenderer(g_config.window, NULL);
  g_config.main_texture = SDL_CreateTexture(g_config.renderer,
                                            SDL_PIXELFORMAT_RGB24,
                                            SDL_TEXTUREACCESS_STREAMING,
                                            g_config.screen_width,
                                            g_config.screen_height);
} /* void sdl_init() */

/*
 * This function will draw and present one frame in the sdl window
 * based on the pixels in g_screen
 *
 * asserts that everything has been initialized
 * returns nothing
 */

void draw_frame() {
  ASSERT(g_config.initialized,
         "Renderer was not initialized before draw_frame() was called");

  /* We don't have to clear the render because we overwrite it all anyway */
  SDL_UpdateTexture(g_config.main_texture,
                    NULL,
                    &g_screen[g_config.screen_height],
                    g_config.screen_width * sizeof(color_t));

  SDL_RenderTexture(g_config.renderer, g_config.main_texture, NULL, NULL);
  SDL_RenderPresent(g_config.renderer);
} /* void draw_frame() */

/*
 * This function will close and quit SDL and g_screen
 * calling this before initialization will throw an error, this is more for
 * error checking then actual necessity
 *
 * returns void
 */

void renderer_quit() {
  free(g_screen);
  g_screen = NULL;

  SDL_DestroyTexture(g_config.main_texture);
  SDL_DestroyRenderer(g_config.renderer);
  SDL_DestroyWindow(g_config.window);
  SDL_Quit();

  /* clear the config / set pointers to NULL */

  memset(&g_config, 0, sizeof(g_config));
} /* void renderer_quit() */

/*
 * This function will clear g_screen
 */

void clear_screen() {
  ASSERT(g_config.initialized,
         "Renderer was not initialized before clear_screen() was called");
  memset(g_screen + g_config.screen_height,
         0,
         g_config.screen_height * g_config.screen_width * sizeof(color_t));
  for (size_t y = 0; y < g_config.screen_height; y++) {
    for (size_t x = 0; x < g_config.screen_width; x++) {
      g_z_buf[y][x] = INFINITY;
    }
  }
} /* void clear_screen() */

/*
 * This function will draw a model onto the camera
 * This is the primary interface function you should call to draw a model
 */

void draw_model(model_t model, const camera_t *cam) {
  ASSERT(g_config.initialized,
         "Renderer was not initialized before draw_model() was called");
  clear_screen();

  for (size_t i = 0; i < model.triangle_cnt; i++) {
    draw_triangle(&model.triangles[i], cam);
  }
} /* void draw_model() */

/*
 * This function will draw a triangle onto a given camera
 * The triangles coordinates should be global
 * This is the main way to draw models on a camera
 */

void draw_triangle(const triangle_t *t, const camera_t *cam) {
  color_t color = t->color;

  vector_t orthonormal_vector = normalize(t->normal);
  vector_t p0 = project_vector(t->vectors[0], cam);
  vector_t p1 = project_vector(t->vectors[1], cam);
  vector_t p2 = project_vector(t->vectors[2], cam);

  if ((p0.z == 0) && (p1.z == 0) && (p2.z == 0)) {
    /* all behind near plane, go next */
    return;
  }

  vector_t p0_p1 = subtract_vector(p1, p0);
  vector_t p1_p2 = subtract_vector(p2, p1);
  vector_t p2_p0 = subtract_vector(p0, p2);

  size_t min_x = MIN(ROUND(MIN(p0.x, MIN(p1.x, p2.x))), g_config.screen_width);
  size_t max_x = MAX(ROUND(MAX(p0.x, MAX(p1.x, p2.x))), 0);
  size_t min_y = MIN(ROUND(MIN(p0.y, MIN(p1.y, p2.y))), g_config.screen_height);
  size_t max_y = MAX(ROUND(MAX(p0.y, MAX(p1.y, p2.y))), 0);

  for (size_t x = min_x; x < max_x; x++) {
    for (size_t y = min_y; y < max_y; y++) {
      vector_t p = {.x = x, .y = y, .z = cam->focal_length};

      vector_t p0_p = subtract_vector(p, p0);
      vector_t p1_p = subtract_vector(p, p1);
      vector_t p2_p = subtract_vector(p, p2);

      char cross_prod_p0_sign = SIGN(cross_product(p0_p1, p0_p).z);
      char cross_prod_p1_sign = SIGN(cross_product(p1_p2, p1_p).z);
      char cross_prod_p2_sign = SIGN(cross_product(p2_p0, p2_p).z);

      if ((cross_prod_p0_sign == cross_prod_p1_sign)
          && (cross_prod_p1_sign == cross_prod_p2_sign)
          && (cross_prod_p2_sign == cross_prod_p0_sign)) {
        /* inside the triangle */
        double distance = ABS(dot_product(orthonormal_vector, p0_p));

        if ((!g_z_buf[y][x]) || (distance <= g_z_buf[y][x])) {
          g_z_buf[y][x] = distance;
          g_screen[y][x] = color;
        }
      }
    }
  }

  /* draw the wireframe */
  draw_line(p0, p1, orthonormal_vector, t->vectors[0], cam, BLACK);
  draw_line(p1, p2, orthonormal_vector, t->vectors[0], cam, BLACK);
  draw_line(p2, p0, orthonormal_vector, t->vectors[0], cam, BLACK);
} /* void draw_triangle() */

/*
 * This will draw a line along the near plane
 * p0 and p1 are on the near plane
 *
 * q is a point on the original triangle, and orthonorm is the orthonormal
 * vector of that triangel. These are used for calculating distance
 *
 * This uses the algorith from hw3 in class
 * returns void
 */

void draw_line(vector_t p0, vector_t p1, vector_t orthonorm, vector_t q,
               const camera_t *cam, color_t color) {
  int x0 = ROUND(p0.x);
  int y0 = ROUND(p0.y);
  int x1 = ROUND(p1.x);
  int y1 = ROUND(p1.y);

  int dx = ABS(x1 - x0);
  int dy = -ABS(y1 - y0);
  int sx = SIGN(x1 - x0);
  int sy = SIGN(y1 - y0);
  int e = dx + dy;

  int x = x0;
  int y = y0;

  while (1) {
    if ((x > 0)
        && (x < g_config.screen_width)
        && (y > 0)
        && (y < g_config.screen_height)) {
      vector_t p = {.x = x, .y = y, .z = cam->focal_length};
      vector_t vec = subtract_vector(p0, p);
      double distance = ABS(dot_product(orthonorm, vec));
      if ((!g_z_buf[y][x]) || (distance <= g_z_buf[y][x])) {
        g_z_buf[y][x] = distance;
        g_screen[y][x] = color;
      }
    }

    if ((2 * e) >= dy) {
      if (x == x1) {
        break;
      }

      e += dy;
      x += sx;
    }

    if ((2 * e) <= dx) {
      if (y == y1) {
        break;
      }

      e += dx;
      y += sy;
    }
  }
} /* void draw_line() */

/*
 * This will draw a axis in a given color
 * This is mostly used for just drawing XYZ axis
 *
 * an axis vector should just be something like <1, 0, 0> (for x axis)
 * magnitude of the vec doesn't matter
 *
 * returns void
 */

void draw_axis(vector_t vec, const camera_t *cam, color_t color) {
  vector_t norm_vec = normalize(vec);
  double axis_lim = (double)(1l << 32);
  vector_t min_v = multiply_vector_by_scalar(norm_vec, -axis_lim);
  vector_t max_v = multiply_vector_by_scalar(norm_vec, axis_lim);

  vector_t minax = project_vector(min_v, cam);
  vector_t maxax = project_vector(max_v, cam);
  double m = (maxax.y - minax.y) / (maxax.x - minax.x);

  /*
   * find the points where the axis intersect the screen using the following
   * y = p.y + m(x - p.x)
   * x = (y - p.y)/m + p.x
   */
  vector_t left_x = {0, minax.y + m * (0 - minax.x), cam->focal_length};
  vector_t right_x = {g_config.screen_width,
                      minax.y + m * (g_config.screen_width - minax.x),
                      cam->focal_length};
  vector_t bottom_y = {((0 - minax.y) / m) + minax.x, 0, cam->focal_length};
  vector_t top_y = {((g_config.screen_height - minax.y) / m) + minax.x,
                    g_config.screen_height,
                    cam->focal_length};

  /*
   * the line of the axis passing through the camera must either
   *  pass through 2 points, in which case we draw a line between them
   *  or doesn't pass through, in which case we do nothing
   */

  vector_t points[2];
  unsigned char cnt = 0;

  if ((isfinite(left_x.y))
      && (left_x.y > 0)
      && (left_x.y < g_config.screen_height)) {
    points[cnt++] = left_x;
  }
  if ((isfinite(right_x.y))
      && (right_x.y > 0)
      && (right_x.y < g_config.screen_height)) {
    points[cnt++] = right_x;
  }
  if ((isfinite(bottom_y.x))
      && (bottom_y.x > 0)
      && (bottom_y.x < g_config.screen_width)) {
    points[cnt++] = bottom_y;
  }
  if ((isfinite(top_y.x))
      && (top_y.x > 0)
      && (top_y.x < g_config.screen_width)) {
    points[cnt++] = top_y;
  }

  if (cnt == 2) {
    draw_line(points[0],
              points[1],
              cam->basis.z,
              (vector_t){0, 0, 0},
              cam,
              color);
  }
} /* void draw_axis() */

/*
 * This will draw a border around the screen to show what is rendered
 * This helps with telling apart what is being drawn outside of our screen
 * and is therefore a result of SDL freaking out
 */

void draw_border(color_t color) {
  for (size_t y = 0; y < g_config.screen_height; y++) {
    g_screen[y][0] = color;
    g_screen[y][g_config.screen_width - 1] = color;
  }

  color_t *top = g_screen[0];
  color_t *bot = g_screen[g_config.screen_height - 1];

  for (size_t x = 0; x < g_config.screen_width; x++) {
    top[x] = color;
    bot[x] = color;
  }
} /* void draw_border() */
