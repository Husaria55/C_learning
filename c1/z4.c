#include <stdio.h>
#include <stdbool.h> 
#include <math.h>

int main() {
    int a,b,c,u,il;
    float nwd;
    u = scanf("%d %d",&a,&b);
    il = a*b;
    if (u==0){
        printf("Error");
        return 0;
    }
    while (b != 0){
        c = a % b;
        a = b;
        b = c;

    }
    printf("%d",il/a);
    return 0;
}