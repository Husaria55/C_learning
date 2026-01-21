#include<stdio.h>

int main(){
    char str[1000];
    int counts[26] = {0};
    fgets(str, 1000, stdin);
    for (int i = 0; str[i] != '\0'; i++) {
        char ch = str[i];
        if (ch >= 'a' && ch <= 'z') {
            counts[ch - 'a']++;
        } else if (ch >= 'A' && ch <= 'Z') {
            counts[ch - 'A']++;
        }
    }
    for (int i = 0; i < 26; i++) {
        if (counts[i] > 0) {
            printf("'%c':%dx ", 'A' + i, counts[i]);
        }
    }
    printf("\n");
    
    return 0;
}