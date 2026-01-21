#include <stdio.h>
#include <ctype.h>
#include <string.h>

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
int morseCoderTxt(const char text[],  char coded[]);

int morseCoderChr(const char ch, char coded[]){
    char znak;
    if (islower(ch)) {
        znak = toupper(ch);
    } else {
        znak = ch;
    }
    size_t morse_code_length = sizeof(kodM)/sizeof(kodM[0]);
    for (int i = 0; i < morse_code_length; i++){
        if (znak == kodM[i].znak){
            strcpy(coded, kodM[i].kod);
            return 0;
        }
    }
    strcpy(coded, "#");
    return 1;
}

int morseCoderTxt(const char text[],  char coded[]){
    size_t text_length = strlen(text);
    coded[0] = '\n';
    char cd[10];
    for (size_t i = 0; i < text_length; i++){
        morseCoderChr(text[i], cd);
        strcat(coded, cd);
        strcat(coded, "/");
    }
    strcat(coded, "/");
    return 0;
}

int main(){
    // char cd[10];
    // int res=morseCoderChr('a', cd);
    // printf("\"%s\" %i",cd,res);
    char cd[100];
    int res=morseCoderTxt("100 LAT AGH",cd);
    printf("\"%s\" %i",cd,res);
    return 0;
}