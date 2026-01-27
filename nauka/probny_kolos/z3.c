#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Funkcja pomocnicza: konwertuje 2 znaki hex na int.
   Zwraca -1 jeśli znaki nie są poprawnymi cyframi szesnastkowymi. */
int hex2int(const char *p) {
    char buf[3];
    buf[0] = p[0];
    buf[1] = p[1];
    buf[2] = '\0';

    if (!isxdigit(buf[0]) || !isxdigit(buf[1])) {
        return -1;
    }
    
    // strtol z bazą 16
    return (int)strtol(buf, NULL, 16);
}

int decodeData(char *line) {
    // 1. Podstawowa walidacja wskaźnika
    if (line == NULL) {
        printf("0\n");
        return 0;
    }

    size_t len = strlen(line);

    // Minimalna długość: 00 (start) + LL (len) + FF (stop) = 6 znaków
    if (len < 6) {
        printf("0\n");
        return 0;
    }

    // 2. Sprawdzenie nagłówka 'b' (musi być "00")
    if (line[0] != '0' || line[1] != '0') {
        printf("0\n");
        return 0;
    }

    // 3. Pobranie liczby danych 'l' (znaki 2 i 3)
    int count = hex2int(line + 2);
    if (count < 0) { // Błąd parsowania hex
        printf("0\n");
        return 0;
    }

    // 4. Weryfikacja całkowitej długości ciągu
    // Oczekiwana długość = 2 (header) + 2 (length byte) + (count * 2) + 2 (footer)
    size_t expectedLen = 4 + (count * 2) + 2;
    
    if (len != expectedLen) {
        printf("0\n");
        return 0;
    }

    // 5. Sprawdzenie stopki 'e' (musi być "FF" lub "ff")
    // Pobieramy dwa ostatnie znaki
    char footer1 = line[len - 2];
    char footer2 = line[len - 1];
    
    // Sprawdzamy case-insensitive (używając tolower)
    if (tolower(footer1) != 'f' || tolower(footer2) != 'f') {
        printf("0\n");
        return 0;
    }

    // 6. Alokacja pamięci na wyniki (aby nie wypisywać w trakcie, jeśli wystąpi błąd w środku)
    // Jeśli count == 0, malloc może zwrócić NULL lub wskaźnik, zależnie od implementacji,
    // ale pętla po prostu się nie wykona.
    int *values = NULL;
    if (count > 0) {
        values = (int *)malloc(count * sizeof(int));
        if (values == NULL) {
            return 0; // Błąd pamięci
        }
    }

    // 7. Parsowanie danych (ddd...)
    const char *dataPtr = line + 4; // Dane zaczynają się po "00" i "LL"
    for (int i = 0; i < count; i++) {
        int val = hex2int(dataPtr);
        if (val < 0) {
            // Znaleziono nieprawidłowy znak hex w sekcji danych
            printf("0\n");
            free(values);
            return 0;
        }
        values[i] = val;
        dataPtr += 2; // Przesunięcie o 2 znaki (następny bajt)
    }

    // 8. Wypisywanie wyniku (gdy wszystko jest OK)
    // Format: "Liczba D1(H1) D2(H2)..."
    printf("%d", count);
    for (int i = 0; i < count; i++) {
        // %d - dziesiętnie
        // %X - szesnastkowo, duże litery (np. 1A, 2B)
        printf(" %d(%X)", values[i], values[i]);
    }
    printf("\n"); // Zakończenie linii dla czytelności

    free(values);
    return 1;
}