#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

int main(){
    char str[200];
    int lista[100];
    fgets(str, 200, stdin);
    int len = strlen(str);
    if(str[len-1] == '\n') {
        str[len-1] = '\0';
        len--;
    }
    int count = 0;
    char *token = strtok(str, ",");
    while(token != NULL && count < 100) {
        lista[count++] = atoi(token);
        token = strtok(NULL, ",");
    }
    printf("%d\n", count);
    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if(lista[j] > lista[j + 1]) {
                int temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
        }
    }
    int start = count > 10 ? count - 10 : 0;
    for(int i = start; i < count; i++) {
        printf("%d ", lista[i]);
    }
    printf("\n");
    return 0;
}