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
#define PRINT_SEP_ROW(wid)                                                     \
  {                                                                            \
    assert(wid >= 2);                                                          \
    char _s[wid + 3];                                                          \
    memset(_s + 3, ' ', wid);                                                  \
    _s[0] = '+';                                                               \
    _s[1] = '-';                                                               \
    _s[2] = '-';                                                               \
    _s[wid + 1] = '+';                                                         \
    _s[wid + 2] = '\0';                                                        \
    _s[wid] = '-';                                                             \
    _s[wid - 1] = '-';                                                         \
    printf("%s\n", _s);                                                        \
  }
#define PRINT_BLANK_ROW(wid)                                                   \
  {                                                                            \
    assert(wid >= 2);                                                          \
    char _s[wid + 3];                                                          \
    memset(_s + 1, ' ', wid + 1);                                              \
    _s[0] = '|';                                                               \
    _s[wid + 1] = '|';                                                         \
    _s[wid + 2] = '\0';                                                        \
    printf("%s\n", _s);                                                        \
  }
#define MATRIX_PRINT_NUM_WIDTH (6)
#define DECIMAL_ACCURACY (2)
#define MAX_FSTRING_LEN (32)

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

  void *allocated = calloc(1,
                           sizeof(matrix_t)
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
} /* matrix_t *create_matrix() */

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
} /* void free_matrix() */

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
  snprintf(fstring,
           MAX_FSTRING_LEN - 1,
           "%%%d.%dlf",
           MATRIX_PRINT_NUM_WIDTH,
           DECIMAL_ACCURACY);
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
} /* void print_matrix() */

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
} /* matrix_t *add_matrix() */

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
} /* matrix_t *multiply_by_scalar() */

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
} /* matrix_t *multiply_matrix() */

/*
 * This function will get the matrix representation of a given vector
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

matrix_t *vector_to_matrix(vector_t vector) {
  matrix_t *res = create_matrix(DIMENSIONS, 1);

  res->data[0][X] = vector.x;
  res->data[0][Y] = vector.y;
  res->data[0][Z] = vector.z;
  res->data[0][T] = 1;

  return res;
} /* matrix_t *vector_to_matrix() */

/*
 * This function will turn a matrix back into a vector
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

vector_t matrix_to_vector(const matrix_t *matrix) {
  assert(matrix->cols == 1);
  assert(matrix->rows == DIMENSIONS);
  return (vector_t){
      .x = matrix->data[0][X],
      .y = matrix->data[0][Y],
      .z = matrix->data[0][Z],
  };
} /* vector_t matrix_to_vector() */

/*
 * This function will transform all vectors of a triangle by a given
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
    matrix_t *pim = vector_to_matrix(triangle.vectors[i]);
    matrix_t *pfm = multiply_matrix(matrix, pim);

    vector_t vector_final = matrix_to_vector(pfm);
    res.vectors[i] = vector_final;
    free_matrix(&pim);
    free_matrix(&pfm);
  }

  return res;
} /* triangle_t transform_by_matrix() */

/*
 * This function will calculate the dot product of two vectors
 * This effectively treats them as vectors from the origin
 *
 * The dot product is probably mostly going to be used for coordinate changes
 * but it also has a ton of other uses, it is equivalent to
 * ||p1||||p2||sin(angle between)
 */

double dot_product(vector_t p_1, vector_t p_2) {
  return p_1.x * p_2.x + p_1.y * p_2.y + p_1.z * p_2.z;
} /* double dot_product() */

/*
 * This function will calculate the cross product of two vectors
 * This effectively treats them as vectors from the origin
 *
 * the cross product has a few interesting properties, most useful
 * that the result is perpendicular to p1 and p2, as well as the magnitude
 * being equivalent to ||p1||||p2||cos(angle between)
 * This lets us use it to find what side of a line a vector is on
 */

vector_t cross_product(vector_t p_1, vector_t p_2) {
  return (vector_t){
      .x = p_1.y * p_2.z - p_1.z * p_2.y,
      .y = -(p_1.x * p_2.z - p_1.z * p_2.x),
      .z = p_1.x * p_2.y - p_1.y * p_2.x,
  };
} /* vector_t cross_product() */

/*
 * This function calculates the tangent of the angle between two vectors
 * this is calculated by
 * ||u x v|| / (u * v)
 * (* represents dot product)
 */

double tangent_between_vectors(vector_t p_1, vector_t p_2) {
  vector_t cross_p = cross_product(p_1, p_2);
  return magnitude(cross_p) / dot_product(p_1, p_2);
} /* double tangent_between_vectors() */

/*
 * This function will add two vectors
 * This works exactly how you think it will
 * for (a,b,c) + (x,y,z) = (a+x,b+y,c+z)
 */

vector_t add_vector(vector_t p_1, vector_t p_2) {
  return (vector_t){
      .x = p_1.x + p_2.x,
      .y = p_1.y + p_2.y,
      .z = p_1.z + p_2.z,
  };
} /* vector_t add_vector() */

/*
 * This function wil subtract two vectors
 * This can be used to get the vector from one vector to another
 * This is also literally just adding p_2 * -1
 */

vector_t subtract_vector(vector_t p_1, vector_t p_2) {
  return add_vector(p_1, multiply_vector_by_scalar(p_2, -1));
} /* vector_t subtract_vector() */

/*
 * This function finds the distance between two vectors
 * the formula is
 * ||p1 - p2||
 */

double distance(vector_t p_1, vector_t p_2) {
  return magnitude(subtract_vector(p_1, p_2));
} /* double distance() */

/*
 * This function will multiply a vector by a scalar
 * for example multpying (x,y,z) by k gives (kx,ky,kz)
 * returns the result
 */

vector_t multiply_vector_by_scalar(vector_t vector, double scalar) {
  return (vector_t){
      .x = vector.x * scalar,
      .y = vector.y * scalar,
      .z = vector.z * scalar,
  };
} /* vector_t multiply_vector_by_scalar() */

/*
 * This function will return the magnitude of a vector
 * this treats the vector as a vector from the origin
 * this is sqrt(x^2 + y^2 + z^2)
 */

double magnitude(vector_t vector) {
  return sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
} /* double magnitude() */

/*
 * This function calculates the projection of vec onto onto
 * the formula is
 * proj_v u = v(u * v / v * v)
 * (* represents dot product)
 */

vector_t projection(vector_t vec, vector_t onto) {
  return multiply_vector_by_scalar(onto,
                                   dot_product(vec, onto)
                                   / dot_product(onto, onto));
} /* vector_t projection() */

/*
 * This function will take a vector and return that vector
 * with the same direction and a magnitude of 1
 */

vector_t normalize(vector_t v) {
  double l = magnitude(v);
  double inv_l = 1 / l;
  return multiply_vector_by_scalar(v, inv_l);
} /* vector_t normalize() */
