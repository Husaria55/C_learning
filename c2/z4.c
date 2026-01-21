#include<stdio.h>

#define MAXN 1000

int main(){
    int tablica[MAXN];
    int pierwsze[MAXN];
    int n, u;
    u = scanf("%d", &n);
    if (u != 1 || n <= 1 || n > MAXN) {
        printf("Range error\n");
        return 1;
    }
    // Sito Eratosthenesa
    for (int i=0; i<n; i++) {
        tablica[i] = 1; // zakładamy, że wszystkie liczby są pierwsze
    }
    tablica[0] = 0; // 1 nie jest liczbą pierwszą
    for (int i=2; i*i <= n; i++) {
        if (tablica[i-1]) {
            for (int j=i*i; j<=n; j+=i) {
                tablica[j-1] = 0; // oznaczamy wielokrotności jako nie pierwsze
            }
        }
    }
    int licznik = 0;
    for (int i=0; i<n; i++) {
        if (tablica[i]) {
            pierwsze[licznik++] = i + 1; // zapisujemy liczby pierwsze
        }
    }
    for (int i=0; i<licznik; i++) {
        printf("%d ", pierwsze[i]);
    }
    printf("\n");
    return 0;
}