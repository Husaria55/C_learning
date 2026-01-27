/*Napisz funkcje szyfrującą i deszyfrującą wykorzystujące szyfr Cezara Szyfr_Cezara. Parametrem funkcji jest klucz, alfabet,  tekst do szyfrowania i tablica na zaszyfrowany tekst.

Dozwolone są tylko znaki z alfabetu "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz ". W przypadku powodzenia funkcja zwraca 1 (true), w przeciwnym wypadku : 0 (false);

Prototypy funkcji:

int szyfrujCezar(const int klucz, const char alf[], const char txt[],char wyn[]);
int dekodujCezar(const int klucz, const char alf[], const char txt[],char wyn[]);
Przykład wywołania: 

szyfrujCezar(3,alfabet,"Ala ma kota",txtSz);
dekodujCezar(3,alfabet,"DodCpdCnrwd",tekst);*/

#include <stdio.h>
#include <string.h>

int szyfrujCezar(const int klucz, const char alf[], const char txt[],char wyn[]);
int dekodujCezar(const int klucz, const char alf[], const char txt[],char wyn[]);

int main(){
    char alphabet[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz ";
    char txt[] = "ala ma kota";
    char wyn[100];
    char wyn1[100];
    int s = szyfrujCezar(300,alphabet,txt,wyn);
    printf("%s\n", wyn);
    dekodujCezar(300, alphabet, wyn, wyn1);
    printf("%s\n", wyn1);
    printf("%d", s);
    return 0;
}

int szyfrujCezar(const int klucz, const char alf[], const char txt[],char wyn[]){
    size_t len = strlen(txt);
    size_t a_len = strlen(alf);
    for(int i = 0; i < len; i++){
        char *res = strchr(alf, txt[i]);
        if(res!=NULL){
            wyn[i]=alf[(klucz + res - alf) % a_len];
        } else {
            return 0;
        }
    }
    wyn[len] = '\0';
    return 1;    
}

int dekodujCezar(const int klucz, const char alf[], const char txt[],char wyn[]){
    size_t len = strlen(txt);
    size_t a_len = strlen(alf);
    for(int i = 0; i < len; i++){
        char *res = strchr(alf, txt[i]);
        if(res!=NULL){
            int idx = -klucz + res - alf;
            while (idx<0){
                idx+=a_len;
            }
            wyn[i] = alf[idx%a_len];
        } else {
            return 0;
        }
    }
    wyn[len] = '\0';
    return 1;   
}
