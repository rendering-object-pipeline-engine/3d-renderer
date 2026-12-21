#ifndef GLOBALS_H
#define GLOBALS_H

#define DEBUG (1)
#define CHECK_ERROR(cond, c)                                                   \
  {                                                                            \
    if (cond) {                                                                \
      if (DEBUG) {                                                             \
        printf("error check %s failed\n", #cond);                              \
      }                                                                        \
      return c;                                                                \
    }                                                                          \
  }

#endif // !GLOBALS_H
