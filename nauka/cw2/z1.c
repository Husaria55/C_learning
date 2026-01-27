/* Napisz program, który określi czy wczytany ciąg znaków jest palindromem tekstowym Palindrom. Wypisz odpowiedni komunikat "To jest palindrom" lub "To nie jest palindrom".

 Uwagi: 

nie rozróżniamy dużych i małych liter
pomijamy białe znaki, np. spacje
Przykład:

We: A to kawa kota

Wy: To jest palindrom

Mogą się przydać:
strlen() ze string.h
islower(), isupper(), tolower(), toupper() z ctype.h*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

int is_palindrome(char text[]);

int main(){
    char text[MAX_LEN];
    if(fgets(text, MAX_LEN, stdin)==NULL){
        printf("Error");
        return 1;
    }
    if (is_palindrome(text)){
        printf("To jest palindrom");
    } else{
        printf("To nie jest palindrom");
    }
    return 0;
}

int is_palindrome(char text[]){
    int len = strlen(text);
    int i = 0;
    int j = len - 1;

    while(i<j){
        if (isspace(text[i]))
        {
            i++;
            continue;
        }
        if (isspace(text[j]))
        {
            j--;
            continue;
        }
        if ( tolower(text[i]) != tolower(text[j]) )
        {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}