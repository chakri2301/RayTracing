#ifndef VEC3_H
#define VEC3_H
#include "others.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

class vec3 {
public:
  float x;
  float y;
  float z;
  vec3() : x{0}, y{0}, z{0} {}
  vec3(float x, float y, float z) : x{x}, y{y}, z{z} {}
  vec3 operator-() const { return vec3(-x, -y, -z); }
  vec3 &operator+=(const vec3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  vec3 &operator*=(float f) {
    x *= f;
    y *= f;
    z *= f;
    return *this;
  }
  vec3 &operator/=(float t) { return *this *= 1 / t; }
  float length() const { return std::sqrt(length_squared()); }

  float length_squared() const { return x * x + y * y + z * z; }
  static vec3 random() {
    return vec3(randomFloat(), randomFloat(), randomFloat());
  }
  static vec3 random(float min, float max) {
    return vec3(randomFloat(min, max), randomFloat(min, max),
                randomFloat(min, max));
  }
  bool nearZero() const {
    float s = 1e-8;
    return (std::fabs(x) < s) && (std::fabs(y) < s) && (std::fabs(z) < s);
  }
};
using point3 = vec3;
inline std::ostream &operator<<(std::ostream &out, const vec3 &v) {
  return out << "(" << v.x << ' ' << v.y << ' ' << v.z << ")";
}
inline vec3 operator+(const vec3 &u, const vec3 &v) {
  return vec3(u.x + v.x, u.y + v.y, u.z + v.z);
}
inline vec3 operator-(const vec3 &u, const vec3 &v) {
  return vec3(u.x - v.x, u.y - v.y, u.z - v.z);
}
inline vec3 operator*(const vec3 &u, const vec3 &v) {
  return vec3(u.x * v.x, u.y * v.y, u.z * v.z);
}
inline vec3 operator*(float t, const vec3 &v) {
  return vec3(t * v.x, t * v.y, t * v.z);
}
inline vec3 operator*(const vec3 &v, float t) { return t * v; }
inline vec3 operator/(const vec3 &v, float t) { return (1 / t) * v; }

inline float dot(const vec3 &u, const vec3 &v) {
  return u.x * v.x + u.y * v.y + u.z * v.z;
}
inline vec3 reflect(const vec3 &normal, const vec3 &ray) {
  return ray - 2 * dot(normal, ray) * normal;
}
inline vec3 refract(const vec3 &rIn, const vec3 &normal, float n1, float n2) {
  vec3 rPerpendicular = (n1 / n2) * (rIn - dot(rIn, normal) * normal);
  vec3 rParallel =
      -std::sqrt(std::fabs(1 - rPerpendicular.length_squared())) * normal;
  return rPerpendicular + rParallel;
}
inline vec3 cross(const vec3 &u, const vec3 &v) {
  return vec3(u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z,
              u.x * v.y - u.y * v.x);
}

inline vec3 unitVector(const vec3 &v) { return v / v.length(); }
inline vec3 randomUnitVector() {
  while (true) {
    vec3 p = vec3::random(-1, +1);
    float lenSq = p.length_squared();
    if (1e-20 < p.length_squared() && p.length_squared() <= 1) {
      return p / lenSq;
    }
  }
}
inline vec3 randomOnHemisphere(const vec3 &N) {
  vec3 v = randomUnitVector();
  if (dot(N, v) > 0) {
    return v;
  } else {
    return -v;
  }
}

#endif