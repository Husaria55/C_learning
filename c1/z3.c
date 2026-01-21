#include <stdio.h>
#include <stdbool.h> 

int main() {
    int n,u;
    long wynik=1;
    u = scanf("%d", &n);
    if ((u==0) || (n < 0)){
        printf("Error");
        return 0;
    } else if (n==0)
    {
        printf("1");
        return 0;
    }
    
    while (n>1){
        wynik *= n;
        n--;

    }
    printf("%li",wynik);
    return 0;
}