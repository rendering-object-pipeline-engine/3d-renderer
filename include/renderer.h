#ifndef RENDERER_H
#define RENDERER_H

#include "geometry.h"
#include "transform.h"

extern color_t **g_screen;

void renderer_init(unsigned int screen_width, unsigned int screen_height);
void renderer_quit();

void draw_frame();
void clear_screen();
void draw_model(model_t, const camera_t *);
void draw_triangle(const triangle_t *, const camera_t *);

void draw_line(vector_t p0, vector_t p1, vector_t orthonorm, vector_t q,
               const camera_t *, color_t);
void draw_axis(vector_t, const camera_t *, color_t);
void draw_border(color_t);

#endif /* ifndef RENDERER_H */
