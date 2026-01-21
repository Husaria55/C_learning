/* Napisz funkcje obliczającą wartość pierwiastka kwadratowego wpisanej liczby metodą Newtona Metoda_Newtona

    wersja 1 - iteracyjnie. sqrtIter
    wersja 2 - rekurencyjnie sqrtRecur

Uwaga: eps<=0.01
Podpowiedź:

można użyć funkcji pomocniczej (rekurencyjnej!):

double sqrtRecurX(double a, double xld);

i ją wywołać:

double sqrtRecur(double number){
    return sqrtRecurX(number,1);
}

Na przykład:
Test 	Wynik

printf("%.4lf",sqrtIter(25.00));

	

5.0000

printf("%.4lf",sqrtRecur(25.00));

	

5.0000*/
#include<stdio.h>
#include<math.h>
double sqrtIter(double number);
double sqrtRecur(double number);
// dopisz poniżej definicje powyższych funkcji
double sqrtIter(double number){
    if(number<0) return -1; //pierwiastek z liczby ujemnej nie jest zdefiniowany
    double eps=0.01;
    double xld=1.0; //wartość początkowa
    double xnew;
    while(1){
        xnew=0.5*(xld + number/xld);
        if(fabs(xnew - xld) < eps){
            break;
        }
        xld=xnew;
    }
    return xnew;
}
double sqrtRecurX(double a, double xld){
    double eps=0.01;
    double xnew=0.5*(xld + a/xld);
    if(fabs(xnew - xld) < eps){
        return xnew;
    } else {
        return sqrtRecurX(a, xnew);
    }
}
double sqrtRecur(double number){
    if(number<0) return -1; //pierwiastek z liczby ujemnej nie jest zdefiniowany
    return sqrtRecurX(number,1.0);
}
int main(){
    double num=25.0;
    printf("Iteracyjnie: %.4lf\n",sqrtIter(num));
    printf("Rekurencyjnie: %.4lf\n",sqrtRecur(num));
    return 0;
}