/* Napisz funkcję sprawdzającą, czy podany ciąg znaków jest poprawnym znakiem wywoławczym krótkofalarskim.

Opis: Znak wywoławczy to unikalny ciąg liter i cyfr, który zawiera: prefiks (HF, SN, SO, SP, SQ, SR, 3Z), cyfrę i kombinację maksymalnie czterech liter i cyfr (na ostatniej pozycji musi być litera). Po cyfrze jest przynajmniej jeden znak. Funkcja zwraca 1 jeśli znak jest poprawny lub 0 w przeciwnym przypadku. 

Przykłady poprawne 'SP9RTJ', 'SP1B', 'HF5ALA'.*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX_L 16
char bands[]="HF,SN,SO,SP,SQ,SR,3Z";
int is_band(const char msg[]);

int main(){
    char msg[MAX_L];
    if(fgets(msg, MAX_L, stdin)==NULL){
        printf("Error");
        return 1;
    }
    int is_or_not = is_band(msg);
    printf("%d", is_or_not);
}

int is_band(const char msg[]){
    size_t len = strlen(msg);
    if (len<4 || len>7){
        return 0;
    }
    size_t b_len = strlen(bands);
    int c1 = 0;
    for(int i = 0; i<b_len; i+=3){
        if(msg[0]==bands[i] && msg[1]==bands[i+1]){
            c1 = 1;
            break;
        }
        
    }
    if(!c1){
        return 0;
    }
    if(!isdigit(msg[2])){
        return 0;
    }
    if(!isalpha(msg[len-2])){
        return 0;
    }
    if(!isalpha(msg[3])){
        return 0;
    }
    for(int i = 4; i < len-1; i++){
        if(isdigit(msg[i])){
            if(!isalpha(msg[i+1])){
                return 0;
            }
        }
    }
    return 1;


}