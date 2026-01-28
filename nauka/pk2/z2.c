#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Definicja typu ---
typedef struct tagPESELData {
    int year;
    int month;
    int day;
    char gen; // 'K' lub 'M'
    int num;  // liczba porządkowa (cyfry 7-10)
    int cdig; // cyfra kontrolna (cyfra 11)
} PESELData;

// --- Prototypy funkcji ---
int cyfraKontrolna(char *line);
int decodePESEL(char *line, PESELData *pd);
void printPESELData(PESELData pd);
void printPESELRangeY(char pe[][12], int n, int fromYear, int toYear);
void printPESELall(char pe[][12], int n);
int sortPESEL(char pe[][12], int n);

// --- Funkcje pomocnicze (opcjonalne, ale przydatne dla czytelności) ---
int getVal(char c) { return c - '0'; }

// 1. Funkcja wyznaczająca cyfrę kontrolną
int cyfraKontrolna(char *line) {
    int wagi[] = {1, 3, 7, 9, 1, 3, 7, 9, 1, 3};
    int suma = 0;
    
    // Sumujemy iloczyny dla pierwszych 10 cyfr
    for (int i = 0; i < 10; i++) {
        suma += getVal(line[i]) * wagi[i];
    }
    
    int m = suma % 10;
    if (m == 0) return 0;
    return 10 - m;
}

// 2. Funkcja dekodująca PESEL
// Zwraca 1 (OK) lub 0 (Błąd)
int decodePESEL(char *line, PESELData *pd) {
    if (strlen(line) != 11) return 0;

    // Pobieranie surowych danych
    int yy = 10 * getVal(line[0]) + getVal(line[1]);
    int mm = 10 * getVal(line[2]) + getVal(line[3]);
    int dd = 10 * getVal(line[4]) + getVal(line[5]);
    
    int ord1 = getVal(line[6]);
    int ord2 = getVal(line[7]);
    int ord3 = getVal(line[8]);
    int ord4 = getVal(line[9]); // To decyduje o płci
    int ctrl = getVal(line[10]);

    // Dekodowanie roku i miesiąca (tylko 1900-1999 i 2000-2099 wg zadania)
    int realYear, realMonth;
    
    if (mm >= 1 && mm <= 12) {
        realYear = 1900 + yy;
        realMonth = mm;
    } else if (mm >= 21 && mm <= 32) {
        realYear = 2000 + yy;
        realMonth = mm - 20;
    } else {
        return 0; // Niepoprawny miesiąc (poza zakresem dekodowania wieku)
    }

    // Walidacja dni w miesiącu
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    // Sprawdzenie roku przestępnego
    if ((realYear % 4 == 0 && realYear % 100 != 0) || (realYear % 400 == 0)) {
        daysInMonth[2] = 29;
    }

    if (dd < 1 || dd > daysInMonth[realMonth]) {
        return 0; // Błąd dnia
    }

    // Ustalanie płci (parzysta = K, nieparzysta = M)
    char plec = (ord4 % 2 == 0) ? 'K' : 'M';

    // Składanie liczby porządkowej (cyfry 7-10)
    int numerPorzadkowy = ord1 * 1000 + ord2 * 100 + ord3 * 10 + ord4;

    // Zapis do struktury
    pd->year = realYear;
    pd->month = realMonth;
    pd->day = dd;
    pd->gen = plec;
    pd->num = numerPorzadkowy;
    pd->cdig = ctrl;

    return 1;
}

// 3. Wypisywanie pojedynczej struktury PESELData
void printPESELData(PESELData pd) {
    // Format: DD.MM.YYYY P NUM C
    printf("%02d.%02d.%04d %c %04d %d\n", pd.day, pd.month, pd.year, pd.gen, pd.num, pd.cdig);
}

// 4. Wypisywanie PESELi z zakresu lat
void printPESELRangeY(char pe[][12], int n, int fromYear, int toYear) {
    PESELData pd;
    for (int i = 0; i < n; i++) {
        if (decodePESEL(pe[i], &pd)) {
            if (pd.year >= fromYear && pd.year <= toYear) {
                printPESELData(pd);
            }
        }
    }
}

// 5. Wypisywanie wszystkich PESELi
void printPESELall(char pe[][12], int n) {
    PESELData pd;
    for (int i = 0; i < n; i++) {
        if (decodePESEL(pe[i], &pd)) {
            printPESELData(pd);
        }
    }
}

// 6. Sortowanie tablicy PESELi (Bąbelkowe dla prostoty)
// Kryterium: Data urodzenia (Rok -> Miesiąc -> Dzień)
int sortPESEL(char pe[][12], int n) {
    char temp[12];
    PESELData pdA, pdB;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            // Musimy zdekodować, aby poprawnie porównać lata (np. 1999 < 2000)
            // Porównywanie stringów "99..." vs "00..." dałoby odwrotny wynik
            int okA = decodePESEL(pe[j], &pdA);
            int okB = decodePESEL(pe[j+1], &pdB);

            // Jeśli dekodowanie się nie uda, traktujemy jako element "mniejszy" lub pomijamy
            // Zakładamy tu, że dane do sortowania są poprawne
            if (!okA || !okB) continue;

            int swapNeeded = 0;

            if (pdA.year > pdB.year) {
                swapNeeded = 1;
            } else if (pdA.year == pdB.year) {
                if (pdA.month > pdB.month) {
                    swapNeeded = 1;
                } else if (pdA.month == pdB.month) {
                    if (pdA.day > pdB.day) {
                        swapNeeded = 1;
                    }
                }
            }

            if (swapNeeded) {
                strcpy(temp, pe[j]);
                strcpy(pe[j], pe[j+1]);
                strcpy(pe[j+1], temp);
            }
        }
    }
    return 1;
}

// --- MAIN (Testy z treści zadania) ---
int main() {
    // TEST 1: Cyfra kontrolna
    printf("--- Test 1 ---\n");
    PESELData pd1;
    char p1_raw[] = "08262374513"; // Oryginał z przykładu ma złą sumę, sprawdzamy obliczanie
    // Uwaga: W przykładzie jest decodePESEL(p1,&pd1) -> potem int ck=cyfraKontrolna(p1);
    // Tutaj dla czystości testu wywołujemy wprost:
    int ck = cyfraKontrolna(p1_raw);
    printf("%i\n", ck); // Oczekiwane: 4 (dla ciągu 0826237451...)

    // TEST 2: Decode i Print
    printf("\n--- Test 2 ---\n");
    char p2[] = "08262374514";
    decodePESEL(p2, &pd1);
    printPESELData(pd1);

    // TEST 3: Sortowanie i PrintAll
    printf("\n--- Test 3 (Sort & All) ---\n");
    char pe[][12] = {
        "08262374514", "70042949368", "57070843873",
        "68100217281", "80071113568", "58121156393",
        "23242672248", "73091424567", "89100324122", "60062195366"
    };
    sortPESEL(pe, 10);
    printPESELall(pe, 10);

    // TEST 4: PrintRangeY
    printf("\n--- Test 4 (Range) ---\n");
    // Przywracamy dane (lub używamy posortowanych, funkcja powinna działać tak samo)
    // Użyjmy tablicy z poprzedniego kroku (jest już posortowana, ale Range filtruje po latach)
    printPESELRangeY(pe, 10, 1980, 2008);

    // TEST 5: Błąd dekodowania
    printf("\n--- Test 5 (Error) ---\n");
    char pErr[] = "08264374514"; // Dzień 43
    int kb = decodePESEL(pErr, &pd1);
    if(kb) printPESELData(pd1); else printf("0\n");

    return 0;
}