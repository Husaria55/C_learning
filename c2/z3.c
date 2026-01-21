#include<stdio.h>
#include<string.h>
#include<math.h>

int main(){
    int w=0, u ,len;
    char n;
    char b[30];
    u = scanf("%s %c", b, &n);
    len = strlen(b);
    if (u != 2) {
        printf("Error\n");
        return 1;
    }
    
    int base = (int)n - 48;
    if (base < 2 || base > 10) {
        printf("Error\n");
        return 1;
    }
    for (int i=0; i<len; i++) {
        if ((int)b[i] - 48 < 0 || (int)b[i] - 48 >= base) {
            printf("Error\n");
            return 1;
        }
        w += ((int)b[i] - 48)*(pow(base, len - 1 - i));
        
    }
    printf("%d\n", w);
    return 0;
}