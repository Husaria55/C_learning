/* Utwórz i wypisz macierz 5×5 gdzie na przekątnych będzie wstawiona wczytana (scanf) liczba typu 'int', a pozostałe elementy będą równe 0.  Format wyniku - macierz liczb. Dla błędnych danych wejściowych (nieliczba, litera, liczba mniejsza od 0) program wypisuje komunikat Error.

Przykład:

We: 2

Wy: 

2 0 0 0 2
0 2 0 2 0
0 0 2 0 0
0 2 0 2 0
2 0 0 0 2*/

#include <stdio.h>


int main(){
    int num;
    if (scanf("%d", &num) != 1 || num < 0){
        printf("Error");
        return 1;
    }
    for(int i = 1; i <= 5; i++){
        for(int j = 1; j <= 5; j++){
            if (i==j || i+j==6){
                printf("%d ", num);
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
    return 0;
}