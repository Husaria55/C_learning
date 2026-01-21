#include<stdio.h>

int main(){
    int n, u;

    u = scanf("%d", &n);
    if (u != 1) {
        printf("Error\n");
        return 1;
    } else if (n < 1)
    {
        printf("Error\n");
        return 1;
    }
    
    for (int i=0; i <= 4; i++) {
        for (int j=0; j <= 4; j++) {
            if (i==j || i + j == 4) {
                printf("%d ", n);
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
    return 0;
}