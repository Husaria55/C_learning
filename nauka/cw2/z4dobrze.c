#include <stdio.h>

#define MAXN 1000

int main() {
    int n;
    
    // 1. Walidacja z poprawnym komunikatem błędu
    if (scanf("%d", &n) != 1 || n < 2 || n > MAXN) {
        printf("Range error");
        return 0; // W zadaniach tego typu zazwyczaj po błędzie kończymy działanie
    }

    // 2. Tablica do Sita. 
    // Indeks tablicy = badana liczba. Wartość 1 = pierwsza, 0 = złożona.
    // Rozmiar MAXN + 1, aby obsłużyć przypadek, gdy n == MAXN.
    int tabPierw[MAXN + 1];

    // Inicjalizacja: Zakładamy, że wszystkie liczby są pierwsze
    for (int i = 0; i <= n; i++) {
        tabPierw[i] = 1;
    }
    
    // 0 i 1 nie są liczbami pierwszymi
    tabPierw[0] = 0;
    tabPierw[1] = 0;

    // 3. WŁAŚCIWY ALGORYTM SITA ERATOSTENESA
    // Idziemy od 2 do pierwiastka z n (wystarczy i*i <= n)
    for (int i = 2; i * i <= n; i++) {
        // Jeśli liczba 'i' nie została skreślona (jest pierwsza)
        if (tabPierw[i] == 1) {
            // To wykreślamy jej wielokrotności, zaczynając od i*i
            // (mniejsze wielokrotności zostały już wykreślone przy mniejszych liczbach)
            for (int j = i * i; j <= n; j += i) {
                tabPierw[j] = 0; // Skreślamy (oznaczamy jako złożoną)
            }
        }
    }

    // 4. Wypisanie wyników
    // Przechodzimy przez tablicę i wypisujemy indeksy, które zostały oznaczone jako 1
    for (int i = 2; i <= n; i++) {
        if (tabPierw[i] == 1) {
            printf("%d ", i);
        }
    }

    return 0;
}