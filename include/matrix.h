#ifndef MATRIX_H
#define MATRIX_H

#include "geometry.h"

typedef struct {
  unsigned int cols;
  unsigned int rows;
  double **data;
} matrix_t;

matrix_t *create_matrix(unsigned int cols, unsigned int rows);
void free_matrix(matrix_t **);
void print_matrix(const matrix_t *);
matrix_t *add_matrix(const matrix_t *, const matrix_t *);
matrix_t *multiply_matrix_by_scalar(const matrix_t *, int);
matrix_t *multiply_matrix(const matrix_t *, const matrix_t *);

matrix_t *vector_to_matrix(vector_t);
vector_t matrix_to_vector(const matrix_t *);
triangle_t transform_by_matrix(triangle_t, const matrix_t *);

double dot_product(vector_t, vector_t);
double magnitude(vector_t);
vector_t normalize(vector_t);
vector_t cross_product(vector_t, vector_t);
vector_t add_vector(vector_t, vector_t);
vector_t subtract_vector(vector_t, vector_t);
double distance(vector_t, vector_t);
double tangent_between_vectors(vector_t, vector_t);
vector_t multiply_vector_by_scalar(vector_t, double);

vector_t projection(vector_t vec, vector_t onto);

#endif // !MATRIX_H
