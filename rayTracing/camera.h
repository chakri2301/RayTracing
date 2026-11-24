#ifndef CAMERA_H
#define CAMERA_H
#include "../math/color.h"
#include "hittable.h"
#include "hittableList.h"
#include "sphere.h"
#include <iostream>
#include <memory>
class camera {
public:
  float aspectRatio = 0.625f;
  int imageWidth = 800;
  void render(hittableList &world) {
    initialize();
    std::cout << "P3\n" << imageWidth << " " << imageHeight << "\n255\n";

    for (int j = 0; j < imageHeight; j++) {
      std::clog << "\rScanlines remaining: " << (imageHeight - j) << ' '
                << std::flush;
      for (int i = 0; i < imageWidth; i++) {
        vec3 pixelCenter = (i * pixeldU) + (j * pixeldV) + pixel00Loc;
        vec3 rayDirection = pixelCenter - cameraCenter;
        ray r(cameraCenter, rayDirection);
        color pColor = RayColor(r, world);
        //std::cout << pColor << "\n";
        write_color(std::cout, pColor);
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
  void initialize() {
    imageHeight = (int)imageWidth * aspectRatio;
    imageHeight = (imageHeight < 1) ? 1 : imageHeight;

    // World
    hittableList world;
    world.add(std::make_shared<sphere>(point3(0, -100.5, -1), 100));
    world.add(std::make_shared<sphere>(point3(0, 0, -1), 0.5));
    // Camera
    float focalLength = 1.0f;
    float viewPortHeight = 2.0f;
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

  color RayColor(ray &r, hittableList &world) {
    hitRecord rec;
    if (world.hit(r, interval(0, infinity), rec)) {
      //std::cout << rec.N << "\n";
      //std::cout << "CameHere\n";
      return 0.5 * (rec.N + color(1, 1, 1));
    }
    vec3 unitV = unitVector(r.direction());
    float a = 0.5 * (unitV.y + 1.0);
    return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
  }
};
#endif
