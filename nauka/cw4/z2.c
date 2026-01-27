/*Napisz funkcję int jakiePasmo(float f)sprawdzającą, czy zadana częstotliwość należy do pasma amatorskiego

wybrane pasma i zakresy jako struktury 
np. pasmo 80m ma zakres od 3,5M-3,8MHz
w odpowiedzi funkcja powinna zwrócić wartość: 80,[..] lub 0 - gdy poza pasmem
typedef struct{
  float pocz;
  float kon;} zakres;
typedef struct{
  int pasmo;
  zakres zakrCz;} pasmaz;
pasmaz pasKrz[]={{80,{3.500,3.800}},{40,{7.000,7.200}},{20,{14.000,14.350}},{15,{21.000,21.450}},{10,{28.000,29.700}*/
#include <stdio.h>

typedef struct{
  float pocz;
  float kon;} zakres;

typedef struct{
  int pasmo;
  zakres zakrCz;} pasmaz;

pasmaz pasKrz[]={{80,{3.500,3.800}},{40,{7.000,7.200}},{20,{14.000,14.350}},{15,{21.000,21.450}},{10,{28.000,29.700}}};

int jakiePasmo(float f){
    int rozmiar = sizeof(pasKrz) / sizeof(pasKrz[0]);
    for(int i = 0; i < rozmiar; i++){
        if(pasKrz[i].zakrCz.pocz<=f && f <= pasKrz[i].zakrCz.kon){
            return pasKrz[i].pasmo;
        }
    }
    return 0;
}
int main(){
    float f = 3.6;
    printf("%d", jakiePasmo(f));
    return 0;
}
