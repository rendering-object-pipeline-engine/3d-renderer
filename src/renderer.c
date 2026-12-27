#include "renderer.h"
#include "geometry.h"
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define ASSERT(cond, msg)                                                      \
  {                                                                            \
    if (!cond) {                                                               \
      fprintf(stderr, "%s", (msg));                                            \
      assert(cond);                                                            \
    }                                                                          \
  }

color_t **g_screen;

struct {
  unsigned int screen_width;
  unsigned int screen_height;
  char initialized;
  SDL_Window *window;
  SDL_Renderer *renderer;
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

  color_t **allocation =
      calloc(1,
             screen_height * sizeof(void *)
             + screen_height * screen_width * sizeof(color_t));

  ASSERT(allocation, "memory allocation at renderer init failed");

  for (unsigned int i = 0; i < screen_height; i++) {
    allocation[i] = (color_t *)(((size_t)(allocation))
                                + screen_height * sizeof(void *)
                                + i * sizeof(color_t) * screen_width);
  }
  g_screen = allocation;

  sdl_init(screen_width, screen_height);

  g_config.screen_width = screen_width;
  g_config.screen_height = screen_height;
  g_config.initialized = 1;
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

  for (unsigned int x = 0; x < g_config.screen_width; x++) {
    for (unsigned int y = 0; y < g_config.screen_height; y++) {
      color_t color = g_screen[y][x];
      SDL_SetRenderDrawColor(g_config.renderer, color.r, color.g, color.b, 255);
      SDL_RenderPoint(g_config.renderer, x, y);
    }
  }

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

  SDL_DestroyRenderer(g_config.renderer);
  SDL_DestroyWindow(g_config.window);
  SDL_Quit();

  /* clear the config / set pointers to NULL */

  memset(&g_config, 0, sizeof(g_config));
} /* void renderer_quit() */
