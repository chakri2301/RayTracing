#ifndef CAMERA_H
#define CAMERA_H
#include "../math/color.h"
#include "fenster.h"
#include "hittable.h"
#include "hittableList.h"
#include "material.h"
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
class camera {
public:
  float aspectRatio = 0.625f;
  int imageWidth = 800;
  int samplesPerPix = 10;
  int maxDepth = 50;
  float vfov = 90;

  void render(hittableList &world) {
    initialize();
    std::cout << "P3\n"
              << imageWidth << " " << imageHeight << "\n255\n";

    for (int j = 0; j < imageHeight; j++) {
      std::clog << "\rScanlines remaining: " << (imageHeight - j) << ' '
                << std::flush;
      for (int i = 0; i < imageWidth; i++) {
        color pColor(0.0, 0.0, 0.0);
        for (int k = 0; k < samplesPerPix; k++) {
          ray r = getRay(i, j);
          pColor += RayColor(r, world, maxDepth) * colorScale;
        }
        write_color(std::cout, pColor);
      }
    }
    std::clog << "\rDone.                 \n";
  }
  void liveRender(hittableList &world) {
    initialize();
    uint32_t *buf;
    buf = (uint32_t *)malloc(imageHeight * imageWidth * sizeof(uint32_t));
    struct fenster f = {.title = "hello", .width = imageWidth, .height = imageHeight, .buf = buf};
    fenster_open(&f);
    for (int i = 0; i < imageWidth; i++) {
      for (int j = 0; j < imageHeight; j++) {
        fenster_pixel(&f, i, j) = 1;
      }
    }
    std::cout << "P3\n"
              << imageWidth << " " << imageHeight << "\n255\n";

    for (int j = 0; j < imageHeight; j++) {
      std::clog << "\rScanlines remaining: " << (imageHeight - j) << ' '
                << std::flush;
      for (int i = 0; i < imageWidth; i++) {
        color pColor(0.0, 0.0, 0.0);
        for (int k = 0; k < samplesPerPix; k++) {
          ray r = getRay(i, j);
          pColor += RayColor(r, world, maxDepth) * colorScale;
        }
        fenster_pixel(&f, i, j) = get_color_for_fenster(pColor);
      }
      if (fenster_loop(&f) != 0) {
        fenster_close(&f);
        return;
      }
    }
    std::clog << "\rDone.                 \n";
  }

private:
  int imageHeight;
  vec3 pixeldU;
  vec3 pixeldV;
  point3 pixel00Loc;
  point3 cameraCenter;
  float colorScale;
  void initialize() {
    imageHeight = (int)imageWidth * aspectRatio;
    imageHeight = (imageHeight < 1) ? 1 : imageHeight;

    // World
    hittableList world;
    // world.add(std::make_shared<sphere>(point3(0, -100.5, -1), 100));
    // world.add(std::make_shared<sphere>(point3(0, 0, -1), 0.5));
    colorScale = 1 / (float)samplesPerPix;
    // Camera
    float focalLength = 1.0f;
    float h = std::tan(degToRad(vfov) / 2);
    float viewPortHeight = 2 * h * focalLength;
    float viewPortWidth = viewPortHeight * (float)(imageWidth) / imageHeight;

    cameraCenter = point3(0, 0, 0);

    vec3 viewPortU = vec3(viewPortWidth, 0, 0);
    vec3 viewPortV = vec3(0, -viewPortHeight, 0);

    pixeldU = viewPortU / imageWidth;
    pixeldV = viewPortV / imageHeight;
    vec3 viewportUpperLeft =
        cameraCenter - vec3(0, 0, focalLength) - viewPortU / 2 - viewPortV / 2;
    pixel00Loc = viewportUpperLeft + 0.5 * (pixeldU + pixeldV);
  }

  color RayColor(ray &r, hittableList &world, int depth) {
    if (depth <= 0) {
      return color(0.0, 0.0, 0.0);
    }
    hitRecord rec;
    color attenutation;
    ray scattered;
    if (world.hit(r, interval(0.0001f, infinity), rec)) {
      if (rec.mat->scatter(r, rec, scattered, attenutation)) {
        return attenutation * RayColor(scattered, world, depth - 1);
      }
      return color(0.0, 0.0, 0.0);
    }
    vec3 unitV = unitVector(r.direction());
    float a = 0.5 * (unitV.y + 1.0);
    return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
  }
  // Get random ray in pixel (i, j)
  ray getRay(int i, int j) const {
    point3 point = pixel00Loc + pixeldU * (i + randomFloat() - 0.5) +
                   pixeldV * (j + randomFloat() - 0.5);
    return ray(cameraCenter, point - cameraCenter);
  }
};
#endif
