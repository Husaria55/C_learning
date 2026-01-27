/*Napisz program, który zliczy liczbę wystąpień każdej z liter w zdaniu. Wypisz tylko te, które wystąpiły co najmniej raz, wg alfabetu, duże litery. Zdanie wpisane jest przez użytkownika. Nie rozróżniamy dużych i małych liter. Pomijamy białe znaki, np. spacje, nowe linie. Zliczamy tylko litery, nie cyfry.

Format wydruku 'LITERA':LICZBAx ...

Przykład:

We: Ala ma kota

Wy. 'A':4x 'K':1x 'L':1x 'M':1x 'O':1x 'T':1x */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX_LEN 100
int main(){
    char text[MAX_LEN];
    int letters[27] = {0};
    if(fgets(text, MAX_LEN, stdin)==NULL){
        printf("Error");
        return 1;
    }
    size_t len = strlen(text);
    for (int i = 0; i < len; i++){
        if(isalpha(text[i])){
            letters[toupper(text[i])-'A']++;
        }
    }
    for (int i=0; i<27; i++){
        if(letters[i]==0){
            continue;
        }
        printf("'%c':%dx ", (char)(i+'A'), letters[i]);
        
    }
    return 0;
}