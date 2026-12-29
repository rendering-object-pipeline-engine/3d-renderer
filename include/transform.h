#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "matrix.h"

matrix_t *get_rotation_matrix(axis_t axis, double rads);
matrix_t *get_translation_matrix(double t_x, double t_y, double t_z);
matrix_t *get_scale_matrix(double s_x, double s_y, double s_z);
matrix_t *get_identity_matrix();

basis_t rotate_basis_global(basis_t basis, axis_t axis, double rads);
basis_t rotate_basis_relative(basis_t basis, axis_t axis, double rads);
vector_t change_vector_coordinates(vector_t, basis_t);
triangle_t change_triangle_coordinates(triangle_t, basis_t);
vector_t project_vector(vector_t, const camera_t *);

#endif // !TRANSFORM_H
