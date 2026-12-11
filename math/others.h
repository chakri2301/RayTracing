#ifndef OTHERS_H
#define OTHERS_H
#include <cstdlib>
#include <limits>
const float infinity = std::numeric_limits<float>::infinity();
const double pi = 3.1415926535897932385;
inline float degToRad(float degrees) { return degrees * pi / 180.0; }
inline float radToDeg(float radians) { return radians * 180 / pi; }
class interval {
private:
  float m;
  float M;

public:
  inline float min() { return m; }
  inline float max() { return M; }
  interval(float min, float max) : m(min), M(max) {};
  inline bool contains(float t) const { return m <= t && t <= M; }
  inline bool surrounds(float t) const { return m < t && t < M; }
  float clamp(float t) const {
    if (t < m)
      return m;
    if (t > M)
      return M;
    return t;
  }
  static const interval empty;
  static const interval universe;
};
inline const interval interval::empty = interval(+infinity, -infinity);
inline const interval interval::universe = interval(-infinity, +infinity);
inline float randomFloat() { return (float)std::rand() / (RAND_MAX + 1.0); }
inline float randomFloat(float min, float max) {
  return min + (max-min)*(float)std::rand() / (RAND_MAX + 1.0);
}
#endif
