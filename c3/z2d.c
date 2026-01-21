/*Napisz funkcję liczącą całkę oznaczoną zadanej funkcji metodą prostokątów Całkowanie_numeryczne*/
#include<stdio.h>
#include<math.h>
double calkaProstokatow(double a, double b, int n, double (*f)(double)){
    double h=(b - a)/n;
    double suma=0.0;
    for(int i=0;i<n;i++){
        double x=a + i*h;
        suma += f(x) * h;
    }
    return suma;
}
double funkcja(double x){
    return x*x; //przykładowa funkcja f(x) = x^2
}
int main(){
    double a=0.0;
    double b=1.0;
    int n=1000; //liczba podprzedziałów
    double wynik=calkaProstokatow(a,b,n,funkcja);
    printf("Całka oznaczona od %.2f do %.2f wynosi: %.4f\n",a,b,wynik);
    return 0;
}
