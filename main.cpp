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
  shared_ptr<material> newMat = make_shared<metal>(color(randomFloat(), randomFloat(), randomFloat()));
  world.add(make_shared<sphere>(point3(randomFloat(-2.5, 2.5), -0.4, randomFloat(-0.5, -2)), 0.1, newMat));
  camera cam;
  cam.aspectRatio = 9.0 / 16.0;
  cam.imageWidth = 800;
  cam.samplesPerPix = 50; // increase Sample rate to reduce the noise
  cam.maxDepth = 50;
  cam.vfov = 90;
  cam.liveRender(world);
}
