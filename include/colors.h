#ifndef COLORS_H
#define COLORS_H

#define COLOR_FROM_HEX(v)                                                      \
  ((color_t){(0x##v >> 16) & 0xFF, (0x##v >> 8) & 0xFF, 0x##v & 0xFF})

#define BLACK COLOR_FROM_HEX(000000)
#define GRAY_V(v) ((color_t){v, v, v})
#define WHITE COLOR_FROM_HEX(FFFFFF)

#define RED COLOR_FROM_HEX(FF0000)
#define BLUE COLOR_FROM_HEX(00FF00)
#define GREEN COLOR_FROM_HEX(0000FF)

#define ORANGE COLOR_FROM_HEX(FFA500)
#define YELLOW COLOR_FROM_HEX(FFFF00)
#define PURPLE COLOR_FROM_HEX(800080)

#define X_AXIS_COLOR RED
#define Y_AXIS_COLOR BLUE
#define Z_AXIS_COLOR GREEN
#endif /* ifndef COLORS_H */
