#ifndef MATERIAL_H
#define MATERIAL_H
#include "../math/color.h"
#include "hittable.h"
#include "ray.h"
#include <type_traits>
class material {
public:
  virtual ~material() = default;

  virtual bool scatter(const ray &rIn, const hitRecord hitrec, ray &scattered,
                       color &attentuation) const {
    return false;
  }
};
class lambertian : public material {
private:
  color albedo;

public:
  lambertian(const color &albedo) : albedo(albedo) {}
  bool scatter(const ray &rIn, const hitRecord hitrec, ray &scattered,
               color &attentuation) const override {
    vec3 scatterDir = hitrec.N + randomUnitVector();
    if (scatterDir.nearZero()) {
      scatterDir = hitrec.N;
    }
    scattered = ray(hitrec.p, scatterDir);
    attentuation = albedo;
    return true;
  }
};
class metal : public material {
private:
  color albedo;

public:
  metal(const color &albedo) : albedo(albedo) {}
  bool scatter(const ray &rIn, const hitRecord hitrec, ray &scattered,
               color &attentuation) const override {
    vec3 scatterDir = reflect(hitrec.N, rIn.direction());
    if (scatterDir.nearZero()) {
      scatterDir = hitrec.N;
    }
    scattered = ray(hitrec.p, scatterDir);
    attentuation = albedo;
    return true;
  }
};
#endif