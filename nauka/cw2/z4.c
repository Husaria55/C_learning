/*Napisz program w C wykorzystujący Sito Eratostenesa do wyznaczenia liczb pierwszych z zakresu [2,n].  Dla błędnych danych 'n<2, n>MAXN, program wypisuje komunikat Range error

Uwaga: Do działania sita wykorzystujemy tablicę o stałym rozmiarze, np. 1000 określonym  makrodefinicją 

#define MAXN 1000
..........
int tabPierw[MAXN];
Przykład:
We: 100
Wy: 2 3 5 7 11 13 17 19 23 29 31 37 41 43 47 53 59 61 67 71 73 79 83 89 97*/

#include <stdio.h>

#define MAXN 1000

int main(){
    int n;
    if (scanf("%d", &n)!= 1 || n < 2 || n > MAXN){
        printf("Error");
        return 1;
    }
    int tabPierw[MAXN];
    int curr_len = 0;
    int is_prime = 1;
    for(int i = 2; i <= n; i++){
        for(int j = 0; j < curr_len; j++){
            if(i%tabPierw[j]==0){
                is_prime = 0;
            }
        }
        if (is_prime){
            tabPierw[curr_len]=i;
            curr_len++;
        }
        is_prime=1;
        
    }
    for(int i = 0; i < curr_len; i++){
        printf("%d ", tabPierw[i]);
    }
    return 0;
}

