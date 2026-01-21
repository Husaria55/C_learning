#include<stdio.h>
#include<string.h>
#include<ctype.h>
/*Napisz funkcję sprawdzającą, czy podany ciąg znaków jest poprawnym znakiem wywoławczym krótkofalarskim.
Opis: Znak wywoławczy to unikalny ciąg liter i cyfr, który zawiera: prefiks (HF, SN, SO, SP, SQ, SR, 3Z), cyfrę i kombinację maksymalnie czterech liter i cyfr (na ostatniej pozycji musi być litera). Po cyfrze jest przynajmniej jeden znak. Funkcja zwraca 1 jeśli znak jest poprawny lub 0 w przeciwnym przypadku. 

Przykłady poprawne 'SP9RTJ', 'SP1B', 'HF5ALA'.*/
char preZn[7][3]={"HF", "SN", "SO", "SP", "SQ", "SR", "3Z"};
int czyZnakKr(char znk[]);
// dopisz PONIŻEJ definicję powyższej funkcji
int czyZnakKr(char znk[]){
    int i,j;
    int len=strlen(znk);
    int poprawny=0;
    if(len<4 || len>7) return 0; //sprawdzenie długości
    //sprawdzenie prefiksu
    for(i=0;i<7;i++){
        if(znk[0]==preZn[i][0] && znk[1]==preZn[i][1]){
            poprawny=1;
            break;
        }
    }
    if(!poprawny) return 0;
    //sprawdzenie cyfry
    if(!isdigit(znk[2])) return 0;
    //sprawdzenie reszty znaków
    for(j=3;j<len-1;j++){
        if(!isalnum(znk[j])) return 0;
    }
    //sprawdzenie ostatniego znaku
    if(!isalpha(znk[len-1])) return 0;

    return 1;
}   
int main(){
    char znk1[]="HF1A23";
    char znk2[]="SN1234";
    char znk3[]="AB1234";
    char znk4[]="SO12#4";
    char znk5[]="SP12345";
    char znk6[]="SR12A3";
    char znk7[]="3Z1B2C";
    printf("%s : %d\n",znk1,czyZnakKr(znk1));
    printf("%s : %d\n",znk2,czyZnakKr(znk2));
    printf("%s : %d\n",znk3,czyZnakKr(znk3));
    printf("%s : %d\n",znk4,czyZnakKr(znk4));
    printf("%s : %d\n",znk5,czyZnakKr(znk5));
    printf("%s : %d\n",znk6,czyZnakKr(znk6));
    printf("%s : %d\n",znk7,czyZnakKr(znk7));
    return 0;
}