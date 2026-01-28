#include <stdio.h>
#include <string.h>

// Definicja struktury (zgodna z poleceniem)
typedef struct {
    char znak;
    char kod[7];
} kodMorsea;

// Tablica kodów Morse'a (zgodna z poleceniem)
// Umieszczamy ją globalnie, aby obie funkcje miały do niej dostęp
kodMorsea kodCyfrMPM[] = {
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
    {'8', "---.."}, {'9', "----."}, {'-', "-....-"}, {'+', ".-.-."}
};

const int LICZBA_KODOW = 12;

// --- Funkcja pomocnicza ---
// Tłumaczy pojedynczy ciąg Morse'a na znak (cyfrę lub operator)
char tlumaczZnak(char* bufor) {
    for (int i = 0; i < LICZBA_KODOW; i++) {
        if (strcmp(kodCyfrMPM[i].kod, bufor) == 0) {
            return kodCyfrMPM[i].znak;
        }
    }
    return '?'; // Znak nieznany
}

// --- Zadanie 1: Funkcja dekodująca liczbę ---
int decodedNumM(char strMNum[]) {
    int wynik = 0;
    char bufor[10];
    int indeksBufora = 0;

    for (int i = 0; strMNum[i] != '\0'; i++) {
        // Sprawdzamy czy to koniec ciągu "//"
        if (strMNum[i] == '/' && strMNum[i+1] == '/') {
            break;
        }

        if (strMNum[i] == '/') {
            // Koniec pojedynczego znaku
            bufor[indeksBufora] = '\0'; // Zamykamy string w buforze
            char z = tlumaczZnak(bufor);
            
            if (z >= '0' && z <= '9') {
                wynik = wynik * 10 + (z - '0');
            }
            
            indeksBufora = 0; // Resetujemy bufor
        } else {
            // Dodajemy kropkę lub kreskę do bufora
            bufor[indeksBufora++] = strMNum[i];
        }
    }
    return wynik;
}

// --- Zadanie 2: Funkcja wyliczająca wyrażenie ---
int decodeExpr(char data[]) {
    int liczba1 = 0;
    int liczba2 = 0;
    char operacja = 0; // Przechowuje '+' lub '-'
    int czyDrugaLiczba = 0; // Flaga: 0 = czytamy liczbę1, 1 = czytamy liczbę2

    char bufor[10];
    int indeksBufora = 0;

    for (int i = 0; data[i] != '\0'; i++) {
        // Sprawdzamy koniec ciągu "//"
        if (data[i] == '/' && data[i+1] == '/') {
            break;
        }

        if (data[i] == '/') {
            // Koniec tokenu
            bufor[indeksBufora] = '\0';
            char z = tlumaczZnak(bufor);

            if (z >= '0' && z <= '9') {
                int cyfra = z - '0';
                if (czyDrugaLiczba == 0) {
                    liczba1 = liczba1 * 10 + cyfra;
                } else {
                    liczba2 = liczba2 * 10 + cyfra;
                }
            } else if (z == '+' || z == '-') {
                operacja = z;
                czyDrugaLiczba = 1; // Przełączamy się na budowanie drugiej liczby
            }

            indeksBufora = 0;
        } else {
            bufor[indeksBufora++] = data[i];
        }
    }

    // Obliczenie wyniku
    int wynik = 0;
    if (operacja == '+') {
        wynik = liczba1 + liczba2;
    } else if (operacja == '-') {
        wynik = liczba1 - liczba2;
    }

    // Wypisanie wyniku zgodnie z poleceniem
    printf("%d\n", wynik);
    
    return wynik;
}

// --- Funkcja main do testowania ---
int main() {
    // Test 1: Dekodowanie liczby 19
    printf("--- Test 1 ---\n");
    char w1[] = ".----/----.//";
    int wynik1 = decodedNumM(w1);
    printf("Wejscie: %s\n", w1);
    printf("Wynik (return): %d\n", wynik1);

    printf("\n--- Test 2 ---\n");
    // Test 2: Wyrażenie 12 + 34 = 46
    // 1(.----) 2(..---) + (.-.-.) 3(...--) 4(....-)
    char w2[] = ".----/..---/.-.-./...--/....-//";
    printf("Wejscie: %s\n", w2);
    printf("Wynik (printf w funkcji): ");
    decodeExpr(w2);

    return 0;
}