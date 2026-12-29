#include "transform.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "geometry.h"
#include "matrix.h"

/*
 * This funcion will rotate an orthonormal basis for a system
 * all angles are in radians
 *
 * This is mostly used for rotating the camera
 *
 * if relative is true, then the rotation will be relative to the basis
 * otherwise it will be relative to the global default basis
 *
 * This is a backend helper function, use 
 *  rotate_basis_global()
 *  or rotate_basis_relative()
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
  matrix_t *res_m =
      relative ? multiply_matrix(as_mat, r_m) : multiply_matrix(r_m, as_mat);
  free_matrix(&as_mat);
  free_matrix(&r_m);

  basis_t res = (basis_t){
      .x =
          (vector_t){
              .x = res_m->data[X][X],
              .y = res_m->data[Y][X],
              .z = res_m->data[Z][X],
          },
      .y =
          (vector_t){
              .x = res_m->data[X][Y],
              .y = res_m->data[Y][Y],
              .z = res_m->data[Z][Y],
          },
      .z =
          (vector_t){
              .x = res_m->data[X][Z],
              .y = res_m->data[Y][Z],
              .z = res_m->data[Z][Z],
          },
  };
  free_matrix(&res_m);
  return res;
} /* basis_t rotate_basis() */

/*
 * This function will rotate a basis around a given axis relative
 * to its current orientation
 *
 * this can be used to rotate the camera
 */

basis_t rotate_basis_relative(basis_t basis, axis_t axis, double rads) {
  return rotate_basis(basis, axis, rads, 1);
} /* basis_t rotate_basis_relative() */

/*
 * This function will rotate a basis around the global coordinate basis
 */

basis_t rotate_basis_global(basis_t basis, axis_t axis, double rads) {
  return rotate_basis(basis, axis, rads, 0);
} /* basis_t rotate_basis_global() */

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
} /* matrix_t *get_rotation_matrix() */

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
} /* matrix_t *get_translation_matrix() */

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
} /* matrix_t *get_identity_matrix() */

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
} /* matrix_t *get_scale_matrix() */

/*
 * This function will calculate the position of the projection of a vector
 * onto a given camera
 *
 * first it will translate the vector into the relative basis of the camera,
 * where x is left/right, y is up/down, and z is out/back
 *
 * formula for x and y of result
 * x = x'/(z'tan(h_fov * .5))
 * y = y'/(z'tan(v_fov * .5))
 *
 * returns the resulting vector
 */

vector_t project_vector(vector_t vector, const camera_t *camera) {
  vector_t seperation = subtract_vector(vector, camera->position);

  vector_t relative = change_vector_coordinates(seperation, camera->basis);
  if (relative.z < camera->focal_length) {
    /* if the vector is behind the camera, return */

    return (vector_t){.x = 0, .y = 0, .z = 0};
  }

  double aspect_ratio = (double)(camera->screen_width) / camera->screen_height;

  return (vector_t){
      .x = camera->screen_width
           * .5
           * (1 + (relative.x / (relative.z * tan(camera->h_fov * .5)))),
      .y = camera->screen_height
           * .5
           * (1
              - aspect_ratio
                    * (relative.y / (relative.z * tan(camera->h_fov * .5)))),
      .z = camera->focal_length,
  };
} /* vector_t project_vector() */

/*
 * This function will return a vector transformed into a new basis
 * formula is
 * res.x = p * b.x / b.x * b.x
 * (* represents dot product)
 */

vector_t change_vector_coordinates(vector_t vector, basis_t basis) {
  assert(IS_VALID_BASIS(basis));

  return (vector_t){
      .x = dot_product(vector, basis.x) / dot_product(basis.x, basis.x),
      .y = dot_product(vector, basis.y) / dot_product(basis.y, basis.y),
      .z = dot_product(vector, basis.z) / dot_product(basis.z, basis.z),
  };
} /* vector_t change_vector_coordinates() */

/*
 * This function will change the change_coordinates of all vectors
 * in a triangle
 * Color is preserved
 *
 * returns the new triangle
 */

triangle_t change_triangle_coordinates(triangle_t triangle, basis_t basis) {
  assert(IS_VALID_BASIS(basis));

  triangle_t res = {};
  res.color = triangle.color;

  for (int i = 0; i < DIMENSIONS - 1; i++) {
    res.vectors[i] = change_vector_coordinates(triangle.vectors[i], basis);
  }

  return res;
} /* triangle_t change_triangle_coordinates() */
