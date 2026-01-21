#include<stdio.h>
#include<string.h>
#include<ctype.h>
#define MAXN 100

int main(){
    char ok[]="To jest palindrom";
    char no[]="To nie jest palindrom";
    char str[MAXN];
    int i, len, is_palindrome=1;
    fgets(str, MAXN, stdin);
    len = strlen(str);
    if(str[len-1] == '\n') {
        str[len-1] = '\0';
        len--;
    }
    for (i=0; i<len; i++){
        str[i] = tolower(str[i]);
        if (!isalnum(str[i])){
            int j;
            for (j=i; j<len; j++){
                str[j] = str[j+1];
            }
            len--;
            i--;
        }
    }

    for(i=0; i<len/2; i++){
        if(str[i] != str[len-1-i]){
            is_palindrome = 0;
            break;
        }
    }
    if(is_palindrome){
        printf("%s\n", ok);
    } else {
        printf("%s\n", no);
    }
  
  return 0;
}