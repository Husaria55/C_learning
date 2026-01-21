#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

int main() {
    float suma;
    int zakres;
    zakres = 1000;
    for (int i=1; i <=zakres; i++){
        suma += rand() % 1000;
    }
    printf("Suma: %.2f\n", suma);
    printf("Średnia: %.2f\n", suma/zakres);
    return 0;
}