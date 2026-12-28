#include "stl_parser.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "geometry.h"

#define ASCII_STL_HEADER "solid"
#define STL_HEADER_LEN (80)
#define STL_TRIANGLE_TAIL_LEN (2)
#define VECTOR_FROM_ARR(a) ((vector_t){.x = a[0], .y = a[1], .z = a[2]})
#define DEFAULT_COLOR ((color_t){.r = 100, .g = 100, .b = 100})
#define DEBUG_PRINT(...) ({ printf(__VA_ARGS__); })

/*
 * This function will set the color property of a triangle
 * for now it just sets it to {100, 100, 100} but we will probably
 * change this to a randomish color later
 */

void set_triangle_color(triangle_t *triangle) {
  triangle->color = DEFAULT_COLOR;
} /* void set_triangle_color() */

/*
 * this function will parse a triangle_t from an stl file
 * the file_p is expected to be at the start of the 50 byte triangle block
 * each block is structured as follows
 *
 * 12 byte normal vector
 * 12 byte point 1
 * 12 byte point 2
 * 12 byte point 3
 * 2 byte mostly useless number
 *
 * will return an unitialized triangle in case of read error, you can check
 * this with IS_VALID_TRI()
 *
 * returns the resulting triangle
 */

triangle_t parse_triangle(FILE *file_p) {
  float normal[DIMENSIONS - 1] = {};
  float point_1[DIMENSIONS - 1] = {};
  float point_2[DIMENSIONS - 1] = {};
  float point_3[DIMENSIONS - 1] = {};

  if ((fread(normal, sizeof(float), DIMENSIONS - 1, file_p) != DIMENSIONS - 1)
      || (fread(point_1, sizeof(float), DIMENSIONS - 1, file_p)
          != DIMENSIONS - 1)
      || (fread(point_2, sizeof(float), DIMENSIONS - 1, file_p)
          != DIMENSIONS - 1)
      || (fread(point_3, sizeof(float), DIMENSIONS - 1, file_p)
          != DIMENSIONS - 1)) {
    DEBUG_PRINT("Failed to parse triangle\n");
    return (triangle_t){};
  }

  triangle_t res = {};
  res.normal = VECTOR_FROM_ARR(normal);
  res.vectors[X] = VECTOR_FROM_ARR(point_1);
  res.vectors[Y] = VECTOR_FROM_ARR(point_2);
  res.vectors[Z] = VECTOR_FROM_ARR(point_3);
  set_triangle_color(&res);

  /* skip the random 2 bytes at the end */

  fseek(file_p, STL_TRIANGLE_TAIL_LEN, SEEK_CUR);

  return res;
} /* triangle_t parse_triangle() */

/*
 * This function will return a model from an stl
 * An stl is formatted mostly as follows
 *
 * 80 byte header nobody cares about
 * 4 bytes uint for the number of triangles in the model
 * a number of 50 byte blocks representing each triangle (see parse_triangle())
 *
 * There is also the possibility this is an ascii STL file, which are
 * quite rare but still technically possible, they always start with "solid"
 * In case of a ascii stl, return an unitialized model_t, we may add this
 * functionality later
 *
 * Returns a unitialized model_t in case of read or open error
 * you can check this with IS_VALID_MOD()
 *
 * returns the resulting model
 */

model_t parse_stl(char *filepath) {
  assert(filepath);

  FILE *file_p = fopen(filepath, "rb");
  if (!file_p) {
    DEBUG_PRINT("Failed to open stl file %s\n", filepath);
    return (model_t){.triangle_cnt = 0, .triangles = NULL};
  }
  DEBUG_PRINT("Succesfully opened stl file %s\n", filepath);

  /* if the file is an ascii stl, say i want a binary instead */

  char *ascii_header = ASCII_STL_HEADER;
  char file_header[] = ASCII_STL_HEADER;
  if (fread(file_header, sizeof(char), strlen(ascii_header), file_p)
      != strlen(ascii_header)) {
    DEBUG_PRINT("Failed to read from %s\n", filepath);
    return (model_t){};
  }
  if (!strncmp(ascii_header, file_header, strlen(ascii_header))) {
    DEBUG_PRINT("File %s is an ascii stl file\n", filepath);
    return (model_t){};
  }
  DEBUG_PRINT("File %s is not an ascii stl file\n", filepath);

  /* We ignore the 80 byte header bc according to wikipedia its useless */

  fseek(file_p, STL_HEADER_LEN, SEEK_SET);

  /* First parse the number of triangles from the next 4 bytes */

  model_t res = {};
  if (fread(&res.triangle_cnt, sizeof(uint32_t), 1, file_p) != 1) {
    DEBUG_PRINT("Failed to read from %s\n", filepath);
    return (model_t){};
  }
  DEBUG_PRINT("stl %s has %u triangles\n", filepath, res.triangle_cnt);

  /* then allocate the triangles and check for any errors while parsing them */

  res.triangles = calloc(res.triangle_cnt, sizeof(triangle_t));
  assert(res.triangles);

  for (int i = 0; i < res.triangle_cnt; i++) {
    res.triangles[i] = parse_triangle(file_p);
    if (!IS_VALID_TRI(res.triangles[i])) {
      DEBUG_PRINT("Failed to read triangle %d\n", i);
      return (model_t){};
    }
  }

  fclose(file_p);
  file_p = NULL;

  DEBUG_PRINT("Succesfully read model %s\n", filepath);

  return res;
} /* model_t parse_stl() */
