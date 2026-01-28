#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Definicja typu (zgodnie z treścią zadania) ---

typedef struct tagTextId {
    char text[100];
    int id;
} textId;

// --- Funkcja pomocnicza: Komparator dla qsort ---
// Porównuje dwa elementy textId na podstawie długości pola text
int compareLen(const void *a, const void *b) {
    const textId *t1 = (const textId *)a;
    const textId *t2 = (const textId *)b;

    size_t len1 = strlen(t1->text);
    size_t len2 = strlen(t2->text);

    if (len1 < len2) return -1;
    if (len1 > len2) return 1;
    return 0;
}

// --- 1. Funkcja sortująca tablicę wg długości zdań ---
int sortTextId(textId ti[], int n) {
    // Sprawdzenie błędów w danych wejściowych
    if (ti == NULL || n <= 0) {
        printf("0");
        return 0;
    }

    // Wywołanie qsort
    // ti - wskaźnik na początek tablicy
    // n - liczba elementów
    // sizeof(textId) - rozmiar jednego elementu
    // compareLen - wskaźnik na funkcję porównującą
    qsort(ti, n, sizeof(textId), compareLen);

    return 1;
}

// --- 2. Funkcja wypisująca identyfikatory ---
int printId(textId ti[], int n) {
    // Sprawdzenie błędów w danych wejściowych
    if (ti == NULL || n <= 0) {
        printf("0");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        printf("%d", ti[i].id);
        // Dodajemy spację po każdym elemencie oprócz ostatniego,
        // aby zachować format "id id id"
        if (i < n - 1) {
            printf(" ");
        }
    }
    // Opcjonalnie: nowa linia dla czytelności (zgodnie z konwencją C)
    // Jeśli system testujący jest rygorystyczny, można to usunąć, 
    // ale w przykładach wyniki są w nowych liniach.
    // printf("\n"); 

    return 1;
}

// --- MAIN do testów (zgodnie z przykładami) ---

int main() {
    printf("--- Test 1 ---\n");
    textId ti1[] = {{"Devil lived", 1}, {"Race fast, safe car", 2}, {"Was it a cat I saw", 3}, {"Able was I ere I saw Elba", 4}};
    printId(ti1, 4);
    printf("\n");

    printf("\n--- Test 2 ---\n");
    textId ti2[] = {{"Devil lived", 1}, {"Race fast, safe car", 2}, {"Was it a cat I saw", 3}, {"Able was I ere I saw Elba", 4}};
    sortTextId(ti2, 4);
    printId(ti2, 4);
    printf("\n");

    printf("\n--- Test 3 ---\n");
    textId ti3[] = {{"Devil lived", 1}, {"Race fast, safe car", 2}, {"Was it a cat I saw", 3}, {"I saw Elba", 4}};
    sortTextId(ti3, 4);
    printId(ti3, 4);
    printf("\n");

    printf("\n--- Test 4 ---\n");
    // Test z pustym stringiem (długość 0)
    textId ti4[] = {{"", 0}, {"Race fast, safe car", 2}, {"Was it a cat I saw", 3}, {"Able was I ere I saw Elba", 4}};
    sortTextId(ti4, 4);
    printId(ti4, 4);
    printf("\n");
    
    printf("\n--- Test 5 (Błąd danych) ---\n");
    // Przekazanie n=0
    sortTextId(ti4, 0);

    return 0;
}