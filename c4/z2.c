#include <stdio.h>

typedef struct{
  float pocz;
  float kon;} zakres;
typedef struct{
  int pasmo;
  zakres zakrCz;} pasmaz;

pasmaz pasKrz[]={{80,{3.500,3.800}},{40,{7.000,7.200}},{20,{14.000,14.350}},{15,{21.000,21.450}},{10,{28.000,29.700}}};
int jakiePasmo(const float f);
int jakiePasmo(const float f){
    size_t arr_size=sizeof(pasKrz)/sizeof(pasKrz[0]);
    for (int i = 0; i < arr_size; i++){
        if (f<=pasKrz[i].zakrCz.kon && f>=pasKrz[i].zakrCz.pocz){
            return pasKrz[i].pasmo;
        } 
    }
    return 0;
}
int main (){
    printf("%d", jakiePasmo(1113.6));
    return 0;
}