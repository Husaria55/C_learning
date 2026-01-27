/* Napisz program liczący rozkład liczby naturalnej n>1 na czynniki pierwsze. Wynik zawiera liczby oddzielone spacjami. Jeśli błędne dane, to program wypisuje "Error".

Przykład:

We: 24

Wy:  2 2 2 3*/

#include <stdio.h>


int main(){
    int num;
    if (scanf("%d", &num) != 1 || num <= 1){
        printf("Error");
        return 1;
    }
    int factor = 2;
    while (factor*factor <= num){
        while(num % factor == 0){
            printf("%d ", factor);
            num /= factor;
        }
        factor++;
    }
    if (num>1){
        printf("%d ", num);
    }
    return 0;   
}

