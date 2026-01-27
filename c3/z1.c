#include<stdio.h>
#include<string.h>

char alfabet[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz ";
int szyfrujCezar(int klucz, char alf[], char txt[],char wyn[]);
int dekodujCezar(int klucz, char alf[], char txt[],char wyn[]);

int szyfrujCezar(int klucz, char alf[], char txt[],char wyn[]){
    int i,j;
    int lenA=strlen(alf);
    int lenT=strlen(txt);
    
    for(i=0;i<lenT;i++){
        for(j=0;j<lenA;j++){
            if(txt[i]==alf[j]){
                wyn[i]=alf[(j+klucz)%lenA];
                break;
            } else if(txt[i]=='#'){
                return 0;
            }
        }
    
    }
    wyn[lenT]='\0';
    
    return 1;
}

int dekodujCezar(int klucz, char alf[], char txt[],char wyn[]){
    int i,j;
    int lenA=strlen(alf);
    int lenT=strlen(txt);
    for(i=0;i<lenT;i++){
        for(j=0;j<lenA;j++){
            if(txt[i]==alf[j]){
                wyn[i]=alf[(j-klucz+lenA)%lenA];
                break;
            } else if (txt[i]=='#'){
                return 0;
            }
        }
    }
    wyn[lenT]='\0';
    
    return 1;
}
int main(){
    char tekst[]="Hello Worl1#23";
    char zaszyfrowany[100];
    char odszyfrowany[100];
    int klucz=300;

    int a = szyfrujCezar(klucz,alfabet,tekst,zaszyfrowany);
    printf("Zaszyfrowany tekst: %s\n",zaszyfrowany);
    printf("a=%d\n",a);
    dekodujCezar(klucz,alfabet,zaszyfrowany,odszyfrowany);
    printf("Odszyfrowany tekst: %s\n",odszyfrowany);
    
     	

    

    return 0;
}