#include "./rayTracing/camera.h"
#include "./rayTracing/hittableList.h"
#include "./rayTracing/material.h"
#include "math/others.h"
#include "math/vec3.h"
#include "rayTracing/sphere.h"
#include <cstdlib>
#include <memory>
using namespace std;

int main() {
  srand(100);
  hittableList world;
  shared_ptr<material> material_ground = make_shared<lambertian>(color(0.8, 0.8, 0.0));
  world.add(make_shared<sphere>(point3(0.0, -200.5, -1.0), 200.0, material_ground));
  for (int i = 0; i < 40; i++) {
    float r = randomFloat();
    if (r <= 0.25) {
      shared_ptr<material> newMat = make_shared<lambertian>(color(randomFloat(), randomFloat(), randomFloat()));
      world.add(make_shared<sphere>(point3(randomFloat(-2.5, 2.5), -0.4, randomFloat(-0.5, -2)), 0.1, newMat));
    } else if (r <= 0.5) {
      shared_ptr<material> newMat = make_shared<metal>(color(randomFloat(), randomFloat(), randomFloat()));
      world.add(make_shared<sphere>(point3(randomFloat(-2.5, 2.5), -0.4, randomFloat(-0.5, -2)), 0.1, newMat));
    } else if (r <= 0.75) {
      shared_ptr<material> newMat = make_shared<fuzzyMetal>(color(randomFloat(), randomFloat(), randomFloat()), 0.2);
      world.add(make_shared<sphere>(point3(randomFloat(-2.5, 2.5), -0.4, randomFloat(-0.5, -2)), 0.1, newMat));
    } else {
      shared_ptr<material> newMat = make_shared<dielectric>(0.5);
      world.add(make_shared<sphere>(point3(randomFloat(-2.5, 2.5), -0.4, randomFloat(-0.5, -2)), 0.1, newMat));
    }
  }
  camera cam;
  cam.aspectRatio = 9.0 / 16.0;
  cam.imageWidth = 800;
  cam.samplesPerPix = 5; // increase Sample rate to reduce the noise
  cam.maxDepth = 50;
  cam.vfov = 90;
  cam.render(world);
}
