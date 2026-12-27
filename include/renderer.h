#ifndef RENDERER_H
#define RENDERER_H

#include "geometry.h"
#include "transform.h"

extern color_t **g_screen;

void renderer_init(unsigned int screen_width, unsigned int screen_height);
void renderer_quit();

void draw_frame();

#endif /* ifndef RENDERER_H */
