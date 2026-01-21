#include <stdio.h>
#include <stdbool.h> 
#include <math.h>

int main() {
    int a,b,c,u;
    u = scanf("%d %d",&a,&b);
    while (b != 0){
        c = a % b;
        a = b;
        b = c;

    }
    printf("%d",a);
    return 0;
}