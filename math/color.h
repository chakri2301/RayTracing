#ifndef COLOR_H
#define COLOR_H

#include "others.h"
#include "vec3.h"

#include <iostream>

using color = vec3;

inline void write_color(std::ostream& out, const color& pixel_color) {
    float r = pixel_color.x;
    float g = pixel_color.y;
    float b = pixel_color.z;

    // Translate the [0,1] component values to the byte range [0,255].
    static const interval intensity(0, 0.999);
    int rbyte = int(255* intensity.clamp(r));
    int gbyte = int(255* intensity.clamp(g));
    int bbyte = int(255* intensity.clamp(b));

    // Write out the pixel color components.
    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif