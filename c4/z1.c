#include <stdio.h>
#include <math.h>

typedef struct{
  float x; 
  float y; 
  float z;} punkt3d;

float odl3d(punkt3d p1,punkt3d p2);

float odl3d(punkt3d p1, punkt3d p2){
    return sqrt(pow(p1.x-p2.x, 2)+pow(p1.y-p2.y, 2)+pow(p1.z-p2.z, 2));
}