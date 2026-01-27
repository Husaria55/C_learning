/*Napisz program liczący n (n > 0) pierwszych wyrazów ciągu Fibonacciego oddzielonych spacjami. Zakładamy, że pierwszy wyraz ciągu to 1, a nie 0. Dla błędnych danych program wypisuje komunikat "Error".
We: 5

Wy: 1 1 2 3 5*/
#include <stdio.h>
int main(){
    int num;
    int is_success = scanf("%d", &num);
    if (is_success != 1 || num <= 0){
        printf("Error");
        return 1;
    }
    int f1 = 1, f2 = 1, c=0;
    for (int i = 1; i <= num; i++){
        printf("%d ",f2);
        c=f1+f2;
        f2=f1;
        f1=c;
    }
    return 0;
}