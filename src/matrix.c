#include "matrix.h"

#include <assert.h>
#include <complex.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "geometry.h"

#define DEBUG (1)
#define PRINT_SEP_ROW(wid) {assert(wid >= 2); \
                                  char _s[wid + 3]; \
                                  memset(_s + 3, ' ', wid); \
                                  _s[0] = '+'; \
                                  _s[1] = '-'; \
                                  _s[2] = '-'; \
                                  _s[wid + 1] = '+'; \
                                  _s[wid + 2] = '\0'; \
                                  _s[wid] = '-'; \
                                  _s[wid - 1] = '-'; \
                                  printf("%s\n", _s);}
#define PRINT_BLANK_ROW(wid) {assert(wid >= 2); \
                                  char _s[wid + 3]; \
                                  memset(_s + 1, ' ', wid + 1); \
                                  _s[0] = '|'; \
                                  _s[wid + 1] = '|'; \
                                  _s[wid + 2] = '\0'; \
                                  printf("%s\n", _s);}
#define MATRIX_PRINT_NUM_WIDTH (6)
#define DECIMAL_ACCURACY (2)
#define MAX_FSTRING_LEN (32)
#define ORTHAGONAL(u, v) (FP_EQ(dot_product(u, v), 0))
#define FP_EQ(a, b) (ABS(a - b) < .00001)
#define IS_VALID_BASIS(b) ( \
                           (ORTHAGONAL((b).x, (b).y)) && \
                           (ORTHAGONAL((b).x, (b).z)) && \
                           (ORTHAGONAL((b).y, (b).z)) && \
                           (FP_EQ(magnitude((b).x), 1)) && \
                           (FP_EQ(magnitude((b).y), 1)) && \
                           (FP_EQ(magnitude((b).z), 1)))

/*
 * This function will allocate a new rows by cols matrix
 * all values will be set to 0
 *
 * asserts that rows and cols are greater than 0
 *
 * returns the pointer to the new matrix
 */

matrix_t *create_matrix(unsigned int rows, unsigned int cols) {
  assert(cols > 0);
  assert(rows > 0);

  void *allocated = calloc(1, sizeof(matrix_t)
                              + (cols * rows) * sizeof(double)
                              + rows * sizeof(void *));
  assert(allocated);

  /* This is just to satisfy the linter, I use a CHECK_ERROR macro
   * for extra info for debugging */

  if (!allocated) {
  }

  matrix_t *res = (matrix_t *)(allocated);
  res->data = (double **)(allocated + sizeof(matrix_t));
  for (size_t i = 0; i < rows; i++) {

    /* We technically don't use double pointers since we know how long each row
     * is, however i like using A[i][j], so we do this instead */

    res->data[i] = (double *)(allocated
                              + sizeof(matrix_t)
                              + rows * sizeof(void *)
                              + i * cols * sizeof(double));
  }

  res->cols = cols;
  res->rows = rows;


  return res;
} /* create_matrix() */

/*
 * This function will free a given matrix and set it to NULL
 *
 * if matrix is NULL does nothing
 *
 * sets *matrix to NULL
 */

void free_matrix(matrix_t **matrix) {
  free(*matrix);
  *matrix = NULL;
} /* free_matrix() */

/*
 * This function will give a visible printout of the matrix
 * This is likely just for debug use
 *
 * asserts that matrix is not NULL
 */

void print_matrix(const matrix_t *matrix) {
  assert(matrix);

  PRINT_SEP_ROW(matrix->cols * (MATRIX_PRINT_NUM_WIDTH + 1 + 1));
  char fstring[MAX_FSTRING_LEN] = "";
  snprintf(fstring, MAX_FSTRING_LEN - 1, "%%%d.%dlf",
           MATRIX_PRINT_NUM_WIDTH, DECIMAL_ACCURACY);
  for (size_t i = 0; i < matrix->rows; i++) {
    printf("|");
    for (size_t j = 0; j < matrix->cols; j++) {
      printf(" ");
      printf(fstring, matrix->data[i][j]);
      printf(" ");
    }
    printf("|\n");
    PRINT_BLANK_ROW(matrix->cols * (MATRIX_PRINT_NUM_WIDTH + 1 + 1))
  }
  PRINT_SEP_ROW(matrix->cols * (MATRIX_PRINT_NUM_WIDTH + 1 + 1));
} /* print_matrix() */

/*
 * This function adds 2 matrices, and returns a new matrix
 *
 * asserts that mat_1 and mat_2 are not NULL and both the same size
 *
 * returns the resulting matrix ON THE HEAP
 */

matrix_t *add_matrix(const matrix_t *mat_1, const matrix_t *mat_2) {
  assert(mat_1);
  assert(mat_2);
  assert(mat_1->cols == mat_2->cols);
  assert(mat_1->rows == mat_2->rows);

  matrix_t *res = create_matrix(mat_1->rows, mat_1->cols);

  for (size_t i = 0; i < mat_1->rows; i++) {
    for (size_t j = 0; j < mat_1->cols; j++) {
      res->data[i][j] = mat_1->data[i][j] + mat_2->data[i][j];
    }
  }
  return res;
} /* add_matrix() */

/*
 * This function multiplies a given matrix by a scalar
 * This will create a copy of this matrix, and does not modify the original
 *
 * asserts that matrix is not NULL
 *
 * returns the resulting matrix ON THE HEAP
 */

matrix_t *multiply_by_scalar(const matrix_t *matrix, int scalar) {
  assert(matrix);

  matrix_t *res = create_matrix(matrix->rows, matrix->cols);

  for (size_t i = 0; i < matrix->rows; i++) {
    for (size_t j = 0; j < matrix->cols; j++) {
      res->data[i][j] = matrix->data[i][j] * scalar;
    }
  }
  return res;
} /* multiply_by_scalar() */

/*
 * This function will multiply two matrixes
 * The order of matrix multiplication does matter, it is not commutative
 *
 * asserts that mat_1 and mat_2 are not NULL
 * asserts that mat_1->cols == mat_2->rows, as otherwise this multiplication
 * cannot be done
 *
 * returns the resulting matrix ON THE HEAP
 */

matrix_t *multiply_matrix(const matrix_t *mat_1, const matrix_t *mat_2) {
  assert(mat_1);
  assert(mat_2);
  assert(mat_1->cols == mat_2->rows);

  matrix_t *res = create_matrix(mat_1->rows, mat_2->cols);

  for (size_t i = 0; i < mat_1->rows; i++) {
    for (size_t j = 0; j < mat_2->cols; j++) {
      for (size_t k = 0; k < mat_1->cols; k++) {
        res->data[i][j] += mat_1->data[i][k] * mat_2->data[k][j];
      }
    }
  }

  return res;
} /* multiply_matrix() */

/*
 * This function will get the rotation matrix for the given axis and angle
 * angle should be in radians
 * axis should be X, Y, or Z
 *
 * asserts that axis is X, Y, or Z
 *
 * returns the resulting matrix ON THE HEAP
 */

matrix_t *get_rotation_matrix(axis_t axis, double rads) {
  assert(IS_VALID_AXIS(axis));

  matrix_t *res = get_identity_matrix();

  switch (axis) {

    /*
     * +--              --+
     * | 1     0      0 0 |
     * | 0 cos() -sin() 0 |
     * | 0 sin()  cos() 0 |
     * | 0     0      0 1 |
     * +--              --+
     */

    case X: {
      res->data[Y][Y] = cos(rads);
      res->data[Y][Z] = -sin(rads);
      res->data[Z][Y] = sin(rads);
      res->data[Z][Z] = cos(rads);
      break;
    }

    /*
     * +--              --+
     * | cos()  0 sin() 0 |
     * |     0  1     0 0 |
     * | -sin() 0 cos() 0 |
     * |      0 0     0 1 |
     * +--              --+
     */

    case Y: {
      res->data[X][X] = cos(rads);
      res->data[X][Z] = sin(rads);
      res->data[Z][X] = -sin(rads);
      res->data[Z][Z] = cos(rads);
      break;
    }

    /*
     * +--              --+
     * | cos() -sin() 0 0 |
     * | sin()  cos() 0 0 |
     * |     0      0 1 0 |
     * |     0      0 0 1 |
     * +--              --+
     */

    case Z: {
      res->data[X][X] = cos(rads);
      res->data[X][Y] = -sin(rads);
      res->data[Y][X] = sin(rads);
      res->data[Y][Y] = cos(rads);
      break;
    }
    default: {

     /* This should never be reachable */

      assert(0);
    }
  }

  return res;
} /* get_rotation_matrix() */

/*
 * This function will get matrix for the given translation
 * This is
 * +--       --+
 * | 1 0 0 t_x |
 * | 0 1 0 t_y |
 * | 0 0 1 t_z |
 * | 0 0 0   1 |
 * +--       --+
 *
 * returns the resulting matrix ON THE HEAP
 */

matrix_t *get_translation_matrix(double t_x, double t_y, double t_z) {
  matrix_t *res = get_identity_matrix();

  res->data[X][T] = t_x;
  res->data[Y][T] = t_y;
  res->data[Z][T] = t_z;

  return res;
} /* get_translation_matrix() */

/*
 * This function returns the 4x4 identity matrix
 * +--     --+
 * | 1 0 0 0 |
 * | 0 1 0 0 |
 * | 0 0 1 0 |
 * | 0 0 0 1 |
 * +--     --+
 *
 * This matrix has the property that multiplying it by another matrix A = A
 * It's also it's own inverse
 * it also has so many other properies but that doesn't really matter rn
 *
 * This makes it used as a basis for a bunch of transformations
 *
 * otherwise returns the resulting matrix ON THE HEAP
 */

matrix_t *get_identity_matrix() {
  matrix_t *res = create_matrix(DIMENSIONS, DIMENSIONS);

  res->data[X][X] = 1;
  res->data[Y][Y] = 1;
  res->data[Z][Z] = 1;
  res->data[T][T] = 1;

  return res;
} /* get_identity_matrix() */

/*
 * This function will get matrix for the given scale transformation
 * This is
 * +--           --+
 * | s_x   0   0 0 |
 * |   0 s_y   0 0 |
 * |   0   0 s_z 0 |
 * |   0   0   0 1 |
 * +--           --+
 *
 * returns the resulting matrix ON THE HEAP
 */

matrix_t *get_scale_matrix(double s_x, double s_y, double s_z) {
  matrix_t *res = create_matrix(DIMENSIONS, DIMENSIONS);

  res->data[X][X] = s_x;
  res->data[Y][Y] = s_y;
  res->data[Z][Z] = s_z;
  res->data[T][T] = 1;

  return res;
} /* get_scale_matrix() */

/*
 * This function will get the matrix representation of a given point
 * This is literally
 * +- -+
 * | x |
 * | y |
 * | z |
 * | 1 |
 * +- -+
 *
 * returns the resulting matrix ON THE HEAP
 */

matrix_t *point_to_matrix(point_t point) {
  matrix_t *res = create_matrix(DIMENSIONS, 1);

  res->data[0][X] = point.x;
  res->data[0][Y] = point.y;
  res->data[0][Z] = point.z;
  res->data[0][T] = 1;

  return res;
} /* point_to_matrix() */

/*
 * This function will turn a matrix back into a point
 * for example
 * +- -+
 * | x |
 * | y |
 * | z |
 * | n |
 * +- -+
 * turns into {x, y, z}
 * n should always be one, but that is not checked by this function
 */

point_t matrix_to_point(const matrix_t *matrix) {
  assert(matrix->cols == 1);
  assert(matrix->rows == DIMENSIONS);
  return (point_t){
    .x = matrix->data[0][X],
    .y = matrix->data[0][Y],
    .z = matrix->data[0][Z],
  };
} /* matrix_to_point() */

/*
 * This function will transform all points of a triangle by a given
 * transform matrix
 * the color will be the same as the original triangle
 *
 * asserts that matrix is the right size (DIMENSIONS x DIMENSIONS) / (4x4)
 *
 * in case of allocations failure, res.err will be set to ALLOCATION_ERROR
 * returns the resultsing triangle
 */

triangle_t transform_by_matrix(triangle_t triangle, const matrix_t *matrix) {
  assert(matrix->cols == DIMENSIONS);
  assert(matrix->rows == DIMENSIONS);

  triangle_t res = {};
  res.color = triangle.color;

  for (size_t i = 0; i < DIMENSIONS - 1; i++) {
    matrix_t *pim = point_to_matrix(triangle.points[i]);
    matrix_t *pfm = multiply_matrix(matrix, pim);

    point_t point_final = matrix_to_point(pfm);
    res.points[i] = point_final;
    free_matrix(&pim);
    free_matrix(&pfm);
  }

  return res;
} /* transform_by_matrix() */

/*
 * This function will calculate the dot product of two points
 * This effectively treats them as vectors from the origin
 *
 * The dot product is probably mostly going to be used for coordinate changes
 * but it also has a ton of other uses, it is equivalent to
 * ||p1||||p2||sin(angle between)
 */

double dot_product(point_t p_1, point_t p_2) {
  return p_1.x * p_2.x + p_1.y * p_2.y + p_1.z * p_2.z;
} /* dot_product() */

/*
 * This function will calculate the cross product of two points
 * This effectively treats them as vectors from the origin
 *
 * the cross product has a few interesting properties, most useful
 * that the result is perpendicular to p1 and p2, as well as the magnitude
 * being equivalent to ||p1||||p2||cos(angle between)
 * This lets us use it to find what side of a line a point is on
 */

point_t cross_product(point_t p_1, point_t p_2) {
  return (point_t){
    .x = p_1.y * p_2.z - p_1.z * p_2.y,
    .y = -(p_1.x * p_2.z - p_1.z * p_2.x),
    .z = p_1.x * p_2.y - p_1.y * p_2.x,
  };
} /* cross_product() */

/*
 * This function calculates the tangent of the angle between two vectors
 * this is calculated by
 * ||u x v|| / (u * v)
 * (* represents dot product)
 */

double tangent_between_points(point_t p_1, point_t p_2) {
  point_t cross_p = cross_product(p_1, p_2);
  return magnitude(cross_p) / dot_product(p_1, p_2);
} /* tangent_between_points() */

/*
 * This function will add two points
 * This works exactly how you think it will
 * for (a,b,c) + (x,y,z) = (a+x,b+y,c+z)
 */

point_t add_point(point_t p_1, point_t p_2) {
  return (point_t){
    .x = p_1.x + p_2.x,
    .y = p_1.y + p_2.y,
    .z = p_1.z + p_2.z,
  };
} /* add_point() */

/*
 * This function wil subtract two points
 * This can be used to get the vector from one point to another
 * This is also literally just adding p_2 * -1
 */

point_t subtract_point(point_t p_1, point_t p_2) {
  return add_point(p_1, multiply_point_by_scalar(p_2, 0 - 1));
} /* subtract_point() */

/*
 * This function finds the distance between two points
 * the formula is
 * ||p1 - p2||
 */

double distance(point_t p_1, point_t p_2) {
  return magnitude(subtract_point(p_1, p_2));
} /* distance() */

/*
 * This function will multiply a point by a scalar
 * for example multpying (x,y,z) by k gives (kx,ky,kz)
 * returns the result
 */

point_t multiply_point_by_scalar(point_t point, int scalar) {
  return (point_t){
    .x = point.x * scalar,
    .y = point.y * scalar,
    .z = point.z * scalar,
  };
} /* multiply_point_by_scalar() */

/*
 * This function will return the magnitude of a point
 * this treats the point as a vector from the origin
 * this is sqrt(x^2 + y^2 + z^2)
 */

double magnitude(point_t point) {
  return sqrt(point.x * point.x + point.y * point.y + point.z * point.z);
} /* magnitude() */

/*
 * This function calculates the projection of vec onto onto
 * the formula is
 * proj_v u = v(u * v / v * v)
 * (* represents dot product)
 */

point_t projection(point_t vec, point_t onto) {
  return multiply_point_by_scalar(onto,
                                  dot_product(vec, onto)
                                  / dot_product(onto, onto));
} /* projection() */

/*
 * This function will return a point transformed into a new basis
 * formula is
 * res.x = p * b.x / b.x * b.x
 * (* represents dot product)
 */

point_t change_point_coordinates(point_t point, basis_t basis) {
  assert(IS_VALID_BASIS(basis));

  return (point_t){
    .x = dot_product(point, basis.x) / dot_product(basis.x, basis.x),
    .y = dot_product(point, basis.y) / dot_product(basis.y, basis.y),
    .z = dot_product(point, basis.z) / dot_product(basis.z, basis.z),
  };
} /* change_point_coordinates() */

/*
 * This function will change the change_coordinates of all points
 * in a triangle
 * Color is preserved
 *
 * returns the new triangle
 */

triangle_t change_triangle_coordinates(triangle_t triangle, basis_t basis) {
  assert(IS_VALID_BASIS(basis));

  triangle_t res = {};
  res.color = triangle.color;

  for (size_t i = 0; i < DIMENSIONS - 1; i++) {
    res.points[i] = change_point_coordinates(triangle.points[i], basis);
  }

  return res;
} /* change_triangle_coordinates() */

/*
 * This funcion will rotate an orthonormal basis for a system
 * all angles are in radians
 *
 * This is mostly used for rotating the camera
 *
 * if relative is true, then the rotation will be relative to the basis
 * otherwise it will be relative to the global default basis
 */

basis_t rotate_basis(basis_t basis, axis_t axis, double rads, char relative) {
  assert(IS_VALID_AXIS(axis));

  matrix_t *as_mat = get_identity_matrix();
  as_mat->data[X][X] = basis.x.x;
  as_mat->data[X][Y] = basis.x.y;
  as_mat->data[X][Z] = basis.x.z;
  as_mat->data[Y][X] = basis.y.x;
  as_mat->data[Y][Y] = basis.y.y;
  as_mat->data[Y][Z] = basis.y.z;
  as_mat->data[Z][X] = basis.z.x;
  as_mat->data[Z][Y] = basis.z.y;
  as_mat->data[Z][Z] = basis.z.z;

  matrix_t *r_m = get_rotation_matrix(axis, rads);
  matrix_t *res_m = relative ? multiply_matrix(as_mat, r_m) :
                               multiply_matrix(r_m, as_mat);
  free_matrix(&r_m);

  basis_t res = (basis_t){
    .x = (point_t){
      .x = res_m->data[X][X],
      .y = res_m->data[Y][X],
      .z = res_m->data[Z][X],
    },
    .y = (point_t){
      .x = res_m->data[X][Y],
      .y = res_m->data[Y][Y],
      .z = res_m->data[Z][Y],
    },
    .z = (point_t){
      .x = res_m->data[X][Z],
      .y = res_m->data[Y][Z],
      .z = res_m->data[Z][Z],
    },
  };
  free_matrix(&res_m);
  return res;
} /* rotate_basis() */

/*
 * This function will calculate the position of the projection of a point
 * onto a given camera
 *
 * first it will translate the point into the relative basis of the camera,
 * where x is left/right, y is up/down, and z is out/back
 *
 * formula for x and y of result
 * x = x'/(z'tan(h_fov * .5))
 * y = y'/(z'tan(v_fov * .5))
 *
 * returns the resulting point
 */

point_t project_point(point_t point, camera_t camera) {
  point_t seperation = subtract_point(point, camera.position);

  point_t relative = change_point_coordinates(seperation, camera.basis);

  if (relative.z < 0) {

    /* if the point is behind the camera, return */

    return (point_t){.x = 0, .y = 0, .z = 0};
  }

  double h_fov = camera.h_fov;
  double v_fov = (1 + 1)
                 * atan((double)(camera.screen_height) / camera.screen_width)
                 * tan(h_fov * .5);

  return (point_t){
    .x = (camera.focal_length * relative.x / (relative.z * tan(.5 * h_fov)))
         * camera.screen_width,
    .y = (camera.focal_length * relative.y / (relative.z * tan(.5 * v_fov)))
         * camera.screen_height,
    .z = camera.focal_length,
  };
} /* project_point() */
