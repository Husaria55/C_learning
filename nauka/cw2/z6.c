/*Napisz program ...

Wczytaj (fgets()) tekst zawierający liczby oddzielone przecinkami (max. 100 liczb) do tablicy, następnie (np.:
wypisz ile wczytano liczb,
posortuj tablicę
wypisz ostatnie 10 elementy tablicy, jeśli liczba elementów była mniejsza niż 10, to wypisz całą tablicę
Porada:
funkcja strtok() ze <string.h> działa podobnie jak split() w Pythonie*/
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#define MAX_N 100
int compare_nums(const void *a, const void *b);

int main(){
    int nums[MAX_N] = {0};
    char input[MAX_N];
    if (fgets(input, MAX_N, stdin)==NULL){
        printf("Error");
        return 0;
    }
    char* token = strtok(input," ,\n");
    int len = 0;
    while(token!=NULL){
        if(isdigit(*token)){
            nums[len]=atoi(token);
            len++;
        }
        token = strtok(NULL, " ,\n");
    }
    printf("%d\n", len);
    qsort(nums, len, sizeof(nums[0]), compare_nums);
    for (int i = 0; i < len; i++){
        printf("%d ", nums[i]);
    }
    return 0;
}

int compare_nums(const void *a, const void *b){
    return (*(int *)a - *(int *)b);
}