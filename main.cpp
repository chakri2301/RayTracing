#include "./rayTracing/camera.h"
#include "./rayTracing/hittableList.h"
#include "math/vec3.h"
#include "rayTracing/sphere.h"
#include <memory>
using namespace std;

int main() {
  hittableList world;
  world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));
  world.add(make_shared<sphere>(point3(0, 0, -1), 0.5));
  // world.add(make_shared<sphere>(point3(1, 0, -2), 0.5));
  // world.add(make_shared<sphere>(point3(-1, 0, -2), 0.5));

  camera cam;
  cam.aspectRatio = 9.0/16.0;
  cam.imageWidth = 800;
  cam.samplesPerPix = 10;
  cam.maxDepth = 50;
  cam.render(world);
}