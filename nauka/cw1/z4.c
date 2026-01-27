/* Napisz program liczący iteracyjne silnię podanej liczby n. 

Uwagi:

0!=1
dla n<0 wypisz "Error"
dla zwiększenia zakresu liczb użyj typu 'long', format "%li"
Przykład:

We: 4

Wy: 24*/
#include <stdio.h>
long int count_factorial(int num){
    if (num == 0){
        return 1;
    }
    return count_factorial(num-1) * num;
}

int main(){
    int num;
    long int n_factorial;
    int is_success = scanf("%d", &num);
    if (is_success != 1 || num < 0){
        printf("Error");
        return 1;
    }
    n_factorial = count_factorial(num);
    printf("%li", n_factorial);
    return 0;
}