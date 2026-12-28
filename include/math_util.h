#ifndef MATH_UTIL_H
#define MATH_UTIL_H

#define PI (3.14159265358979323846)
#define ABS(n) ((n) == 0 ? 0 : ((n) > 0 ? (n) : -(n)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define DEG_TO_RAD(d) ((d) * (PI / 180))
#define RAD_TO_DEG(r) ((r) * (180 / PI))
#define SIGN(n) ((n) > 0 ? 1 : ((n) < 0 ? -1 : 0))
#define ROUND(n) ((size_t)(n + .5))

#endif /* ifndef MATH_UTIL_H */
