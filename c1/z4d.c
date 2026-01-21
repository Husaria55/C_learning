#include<stdio.h>

int main() {
    int n,u;
    u = scanf("%d", &n);
    if (u == 0 || n < 0) {
        printf("Error");
        return 0;
    }
    /*metoda Newtona */
    float x = n;
    float y = 1;
    float e = 0.00001; /*tutaj jest dokładność*/
    while (x - y > e) {
        x = (x + y) / 2;
        y = n / x;
    }
    printf("%.5f", x);
}