/*Napisz funkcję liczącą liczbę 𝛑 metodą Monte Carlo Metoda_Monte_Carlo*/
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
double obliczPi(int n){
    int i,licznik=0;
    double x,y;
    srand(time(NULL));
    for(i=0;i<n;i++){
        x=(double)rand()/(double)RAND_MAX; //losowanie x z przedziału [0,1]
        y=(double)rand()/(double)RAND_MAX; //losowanie y z przedziału [0,1]
        if(x*x + y*y <= 1.0){
            licznik++;
        }
    }
    return 4.0 * (double)licznik / (double)n;
}
int main(){
    int n=1000000; //liczba punktów losowanych
    double pi=obliczPi(n);
    printf("Przybliżona wartość liczby π: %.6f\n",pi);
    return 0;
}