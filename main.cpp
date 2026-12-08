#include "./rayTracing/camera.h"
#include "./rayTracing/hittableList.h"
#include "./rayTracing/material.h"
#include "math/vec3.h"
#include "rayTracing/sphere.h"
#include <memory>
using namespace std;

int main() {
  hittableList world;
  // world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));
  // world.add(make_shared<sphere>(point3(0, 0, -1), 0.5));
  // world.add(make_shared<sphere>(point3(1, 0, -2), 0.5));
  // world.add(make_shared<sphere>(point3(-1, 0, -2), 0.5));
  shared_ptr<material> material_ground =
      make_shared<lambertian>(color(0.8, 0.8, 0.0));
  shared_ptr<material> material_center =
      make_shared<lambertian>(color(0.1, 0.2, 0.5));
  shared_ptr<material> material_left = make_shared<dielectric>(1.5);
  shared_ptr<material> material_left_inner = make_shared<dielectric>(1.0/1.5);
  shared_ptr<material> material_right =
      make_shared<fuzzyMetal>(color(0.8, 0.6, 0.2), 0.9f);
  world.add(
      make_shared<sphere>(point3(0.0, -100.5, -1.0), 100.0, material_ground));
  world.add(make_shared<sphere>(point3(0.0, 0.0, -1.2), 0.5, material_center));
  world.add(make_shared<sphere>(point3(-1.0, 0.0, -1.0), 0.5, material_left));
  world.add(make_shared<sphere>(point3(-1.0, 0.0, -1.0), 0.4, material_left_inner));
  world.add(make_shared<sphere>(point3(1.0, 0.0, -1.0), 0.5, material_right));

  camera cam;
  cam.aspectRatio = 9.0 / 16.0;
  cam.imageWidth = 1200;
  cam.samplesPerPix = 50; // increase Sample rate to reduce the noise
  cam.maxDepth = 50;
  cam.render(world);
}
