//Napisz funkcję liczącą całkę oznaczoną zadanej funkcji metodą Monte Carlo.
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

double calkaMonteCarlo(double a, double b, int n, double (*f)(double)){
    int i;
    double x, suma = 0.0;
    double h = b - a;
    for(i = 0; i < n; i++){
        x = a + h * ((double)rand() / (double)RAND_MAX); // losowanie x z przedziału [a,b]
        suma += f(x);
    }
    return h * suma / (double)n;
}
double funkcja(double x){
    return x; //przykładowa funkcja f(x) = x^3
}
int main(){
    double a=0.0;
    double b=10.0;
    int n=100000; //liczba losowań
    double wynik=calkaMonteCarlo(a,b,n,funkcja);
    printf("Całka oznaczona od %.2f do %.2f wynosi: %.4f\n",a,b,wynik);
    return 0;
}
