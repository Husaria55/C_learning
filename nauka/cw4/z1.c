/*Napisz funkcję zwracającą odległość pomiędzy dwoma punktami (przestrzeń euklidesowa) podanymi jako struktury 

typedef struct{
  float x; 
  float y; 
  float z;} punkt3d;
wywołanie funkcji 'float odl3d(punkt3d p1,punkt3d p2);'

np. dla p1: (1.23,6.8,-1.9) p2:(8.9,6.2,0.6), 

       wywołanie funkcji odl3d(p1,p2)*/

#include <stdio.h>
#include <math.h>
typedef struct{
    float x;
    float y;
    float z;} punkt3d;

float distance(const punkt3d *a, const punkt3d *b);
int main(){
    punkt3d p1 = {3,4,0};
    punkt3d p2 = {0,0,0};
    printf("%f", distance(&p1,&p2));
    return 0;
}

float distance(const punkt3d *a, const punkt3d *b){
    return sqrt(pow(a->x-b->x,2)+pow(a->y-b->y,2)+pow(a->z-b->z,2));
}