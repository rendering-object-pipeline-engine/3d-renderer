#ifndef MATRIX_H
#define MATRIX_H

#include "geometry.h"

typedef struct {
  unsigned int cols;
  unsigned int rows;
  double **data;
} matrix_t ;

matrix_t *create_matrix(unsigned int cols, unsigned int rows);
void free_matrix(matrix_t **);
void print_matrix(const matrix_t *);
matrix_t *add_matrix(const matrix_t *, const matrix_t *);
matrix_t *multiply_matrix_by_scalar(const matrix_t *, int);
matrix_t *multiply_matrix(const matrix_t *, const matrix_t *);

matrix_t *get_rotation_matrix(axis_t axis, double rads);
matrix_t *get_translation_matrix(double t_x, double t_y, double t_z);
matrix_t *get_scale_matrix(double s_x, double s_y, double s_z);
matrix_t *get_identity_matrix();

matrix_t *point_to_matrix(point_t);
point_t matrix_to_point(const matrix_t *);
triangle_t transform_by_matrix(triangle_t, const matrix_t *);

double dot_product(point_t, point_t);
double magnitude(point_t);
point_t cross_product(point_t, point_t);
point_t add_point(point_t, point_t);
point_t subtract_point(point_t, point_t);
double distance(point_t, point_t);
double tangent_between_points(point_t, point_t);
point_t multiply_point_by_scalar(point_t, int);

point_t projection(point_t vec, point_t onto);
point_t change_point_coordinates(point_t, basis_t);
point_t change_point_coordinates(point_t, basis_t);
basis_t rotate_basis(basis_t basis, axis_t axis, double rads, char relative);
point_t project_point(point_t, camera_t);
#endif // !MATRIX_H
