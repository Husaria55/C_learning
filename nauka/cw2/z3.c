/*Napisz program przeliczający dowolną liczbę o podstawie z zakresu 2..9 na liczbę dziesiętną. Gdy pojawią się błędne dane program wypisuje Error.

Na wejściu: liczba podana znakowo (char[10]) oraz podstawa (liczba całkowita z zakresu 2..9),
Na wy liczba o podstawie 10. 
Np. liczbę dwójkową '0101' na dziesiętną '5'.

Przykład:
We: 0101 2
Wy: 5*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
int number_system_converter(char num[], int old_base);

int main(){
    int old_base, new_base, res;
    char num[10];
    if (scanf("%s %d", num, &old_base) != 2){
        printf("Error");
        return 1;
    }
    res = number_system_converter(num, old_base);
    if (res == -1){
        printf("Error");
        return 1;
    }
    printf("%d", res);
    return 0;
}

int number_system_converter(char num[], int old_base){
    int base_ten = 0;
    int power = 1;
    for (int i = strlen(num)-1; i >= 0 ; i--){
        if (!isdigit(num[i])){
            return -1;
        }
        base_ten += power * (num[i]-'0');
        power*=old_base;
    }
    return base_ten;
}