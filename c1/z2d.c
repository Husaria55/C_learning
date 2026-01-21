#include<stdio.h>

int main() {
    int n,u;
    u = scanf("%d", &n);
    if (u == 0 || n < 1) {
        printf("Error");
        return 0;
    }
    int czynnik;
    while (n > 1) {
        czynnik = 2;
        while (n % czynnik != 0) {
            czynnik++;
        }
        printf("%d ", czynnik);
        n = n / czynnik;
    }
}