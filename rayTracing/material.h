#ifndef MATERIAL_H
#define MATERIAL_H
#include "../math/color.h"
#include "hittable.h"
#include "ray.h"
#include <cmath>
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
class fuzzyMetal : public material {
private:
  color albedo;
  float fuzzy;

public:
  fuzzyMetal(const color &albedo, float fuzzy)
      : albedo(albedo), fuzzy((fuzzy > 0) && (fuzzy < 1) ? fuzzy : 1) {}
  bool scatter(const ray &rIn, const hitRecord hitrec, ray &scattered,
               color &attentuation) const override {
    vec3 scatterDir =
        reflect(hitrec.N, rIn.direction()) + fuzzy * randomUnitVector();
    if (scatterDir.nearZero()) {
      scatterDir = hitrec.N;
    }
    scattered = ray(hitrec.p, scatterDir);
    attentuation = albedo;
    return (dot(scatterDir, hitrec.N) > 0);
  }
};
class dielectric : public material {
private:
  float refractionIndex;

public:
  dielectric(float refractionIndex) : refractionIndex(refractionIndex) {}
  bool scatter(const ray &rIn, const hitRecord hitrec, ray &scattered,
               color &attentuation) const override {
    attentuation = color(1, 1, 1);
    float ri = hitrec.frontFace ? refractionIndex : 1.0 / refractionIndex;
    vec3 unitRIn = unitVector(rIn.direction());
    float cosTheta = std::fmin(dot(-unitRIn, hitrec.N), 1.0);
    float sinTheta = std::sqrt(1.0 - cosTheta * cosTheta);

    vec3 direction;
    if (sinTheta / ri > 1.0 || reflectance(cosTheta, 1.0 / ri) > randomFloat()) {
      direction = reflect(hitrec.N, unitRIn);
    } else {
      direction = refract(unitRIn, hitrec.N, 1, ri);
    }
    scattered = ray(hitrec.p, direction);
    return true;
  }
  static float reflectance(float cosine, float refraction_index) {
    float r0 = (1 - refraction_index) / (1 + refraction_index);
    r0 = r0 * r0;
    return r0 + (1 - r0) * std::pow((1 - cosine), 5);
  }
};
#endif