#ifndef COLOR_H
#define COLOR_H

#include "others.h"
#include "vec3.h"

#include <cmath>
#include <iostream>

using color = vec3;
inline float linearToGamma(float val) {
  if (val > 0) {
    return std::sqrt(val);
  }
  return 0;
}
inline void write_color(std::ostream &out, const color &pixel_color) {
  float r = linearToGamma(pixel_color.x);
  float g = linearToGamma(pixel_color.y);
  float b = linearToGamma(pixel_color.z);

  // Translate the [0,1] component values to the byte range [0,255].
  static const interval intensity(0, 0.999);
  int rbyte = int(255 * intensity.clamp(r));
  int gbyte = int(255 * intensity.clamp(g));
  int bbyte = int(255 * intensity.clamp(b));

  // Write out the pixel color components.
  out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}
inline unsigned int get_color_for_fenster(const color &pixel_color) {
  float r = linearToGamma(pixel_color.x);
  float g = linearToGamma(pixel_color.y);
  float b = linearToGamma(pixel_color.z);

  // Translate the [0,1] component values to the byte range [0,255].
  static const interval intensity(0, 0.999);
  unsigned int rbyte = int(255 * intensity.clamp(r));
  unsigned int gbyte = int(255 * intensity.clamp(g));
  unsigned int bbyte = int(255 * intensity.clamp(b));
  return ((rbyte << 16) + (gbyte << 8) + bbyte);
}

#endif
