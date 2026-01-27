/*Kodowanie - kod Morse'a

kod Morse'a udostępniony jest w w tablicy struktur, 
kodujemy tylko cyfry, litery i spację
nie rozróżniamy dużych i małych liter, zamieniamy na duże litery 
wykorzystaj ww. tablicę do napisania 2. funkcji:
 kodowanie jednego znaku  -> 'int morseCoderChr(const char ch, char coded[]);'
 kodowanie tekstu -> 'int morseCoderTxt(const char text[], char coded[]);'
funkcje zwracają 0 gdy nie ma błędu, 1 gdy jest błąd
kodowania tekstu 
we: „100 LAT AGH” 
wy: ".----/-----/-----//.-../.-/-//.-/--./....//" 0
uwaga: pozostałe znaki kodujemy do '#', np. A$ → .-/#//
typedef struct{
    char znak;
    char kod[7];
  } kodMorsea; 
kodMorsea kodM[]=
  {{'1',".----"},{'2',"..---"},{'3',"...--"},{'4',"....-"},{'5',"....."},{'6',"-...."},
   {'7',"--..."},{'8',"---.."},{'9',"----."},{'0',"-----"},
   {'A',".-"},{'B',"-..."},{'C',"-.-."},{'D',"-.."},{'E',"."},{'F',"..-."},{'G',"--."},
   {'H',"...."},{'I',".."},{'J',".---"},{'K',"-.-"},{'L',".-.."},{'M',"--"},{'N',"-."},
   {'O',"---"},{'P',".--."},{'Q',"--.-"},{'R',".-."},{'S',"..."},{'T',"-"},{'U',"..-"},
   {'V',"...-"},{'W',".--"},{'X',"-..-"},{'Y',"-.--"},{'Z',"--.."},{' ',""}};*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX_L 15
typedef struct{
    char znak;
    char kod[7];
} kodMorsea;

kodMorsea kodM[]=
{{'1',".----"},{'2',"..---"},{'3',"...--"},{'4',"....-"},{'5',"....."},{'6',"-...."},
{'7',"--..."},{'8',"---.."},{'9',"----."},{'0',"-----"},
{'A',".-"},{'B',"-..."},{'C',"-.-."},{'D',"-.."},{'E',"."},{'F',"..-."},{'G',"--."},
{'H',"...."},{'I',".."},{'J',".---"},{'K',"-.-"},{'L',".-.."},{'M',"--"},{'N',"-."},
{'O',"---"},{'P',".--."},{'Q',"--.-"},{'R',".-."},{'S',"..."},{'T',"-"},{'U',"..-"},
{'V',"...-"},{'W',".--"},{'X',"-..-"},{'Y',"-.--"},{'Z',"--.."},{' ',""}};

int morseCoderChr(const char ch, char coded[]);
int morseCoderTxt(const char text[], char coded[]);

int main(){
    char ch = 'A';
    char coded[MAX_L];
    char text[]="100 LAT AGH";
    char zakod[200];
    morseCoderChr(ch, coded);
    printf("%s\n", coded);
    morseCoderTxt(text, zakod);
    printf("%s", zakod);
    return 0;
}

int morseCoderChr(const char ch, char coded[]){
    coded[0]='\0';
    int len = sizeof(kodM)/sizeof(kodM[0]);
    for(int i=0; i<len; i++){
        if(toupper(ch)==kodM[i].znak){
            strcpy(coded,kodM[i].kod);
            return 0;
        }
    }
    strcpy(coded, "#");
    return 1;
}

int morseCoderTxt(const char text[], char coded[]){
    coded[0] = '\0';
    int len = strlen(text);
    char kod[MAX_L];
    for(int i=0; i<len;i++){
        int s = morseCoderChr(text[i], kod);
        strcat(coded, kod);
        strcat(coded, "/");
    }
    strcat(coded, "/");
    return 0;
}
