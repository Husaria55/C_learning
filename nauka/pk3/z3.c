#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definicja nowego typu
typedef struct tagTextId {
    char text[100];
    int id;
} textId;

// --- Funkcja pomocnicza do qsort (komparator) ---
int compare(const void *a, const void *b) {
    textId *t1 = (textId *)a;
    textId *t2 = (textId *)b;
    // Sortowanie rosnąco wg kodu ASCII pierwszej litery tekstu
    return (t1->text[0] - t2->text[0]);
}

// --- 1. Funkcja sortująca tablicę wg pierwszej litery tekstu ---
int sortTextId(textId ti[], int n) {
    // Sprawdzenie poprawności danych wejściowych
    if (ti == NULL || n <= 0) {
        printf("0");
        return 0;
    }

    qsort(ti, n, sizeof(textId), compare);
    return 1;
}

// --- 2. Funkcja wypisująca identyfikatory ---
int printId(textId ti[], int n) {
    // Sprawdzenie poprawności danych wejściowych
    if (ti == NULL || n <= 0) {
        printf("0");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        printf("%d", ti[i].id);
        // Dodaj spację, jeśli to nie jest ostatni element
        if (i < n - 1) {
            printf(" ");
        }
    }
    printf("\n"); // Nowa linia dla czytelności po zakończeniu wypisywania
    return 1;
}

// --- 3. Funkcja wczytująca dane ze stringu do dynamicznej tablicy ---
int getData(char *line, textId **ppt, int *pn) {
    // Sprawdzenie podstawowych błędów wejścia
    if (line == NULL || ppt == NULL || pn == NULL) {
        printf("0");
        return 0;
    }

    // Krok 1: Zliczanie elementów (liczba średników + 1)
    int count = 1;
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == ';') {
            count++;
        }
    }

    // Krok 2: Alokacja pamięci
    *ppt = (textId *)malloc(count * sizeof(textId));
    if (*ppt == NULL) {
        printf("0"); // Błąd alokacji
        return 0;
    }

    // Krok 3: Parsowanie stringa
    // Używamy kopii, aby strtok nie zniszczył oryginału (jeśli to istotne),
    // ale w zadaniu 'line' jest modyfikowalną tablicą, więc działamy bezpośrednio.
    // Uwaga: strtok jest destrukcyjny.
    
    int idx = 0;
    char *token = strtok(line, ";");

    while (token != NULL) {
        // Token ma format "id:text", np. "11:Devil lived"
        char *colonPos = strchr(token, ':');
        
        if (colonPos != NULL) {
            // Rozdzielamy id i text w miejscu dwukropka
            *colonPos = '\0'; // Zamieniamy ':' na koniec stringa dla ID
            
            (*ppt)[idx].id = atoi(token); // Część przed dwukropkiem
            strcpy((*ppt)[idx].text, colonPos + 1); // Część po dwukropku
            
            idx++;
        } else {
            // Błędny format danych (brak dwukropka)
            free(*ppt); // Zwolnij pamięć, bo wystąpił błąd
            *ppt = NULL;
            printf("0");
            return 0;
        }

        token = strtok(NULL, ";");
    }

    *pn = count;
    return 1;
}

// --- MAIN do testów (zgodnie z przykładami) ---
int main() {
    printf("--- Test 1 ---\n");
    textId ti1[] = {{"Devil lived",1},{"Race fast, safe car",2},{"Was it a cat I saw",3},{"Able was I ere I saw Elba",4}};
    printId(ti1, 4);

    printf("--- Test 2 ---\n");
    textId ti2[] = {{"Devil lived",1},{"Race fast, safe car",2},{"Was it a cat I saw",3},{"Able was I ere I saw Elba",4}};
    sortTextId(ti2, 4);
    printId(ti2, 4);

    printf("--- Test 3 ---\n");
    textId ti3[] = {{"Devil lived",1},{"Race fast, safe car",2},{"Was it a cat I saw",3},{"I saw Elba",4}};
    sortTextId(ti3, 4);
    printId(ti3, 4);

    printf("--- Test 4 ---\n");
    textId ti4[] = {{"Za",1},{"Race fast, safe car",2},{"Was it a cat I saw",3},{"Able was I ere I saw Elba",4}};
    sortTextId(ti4, 4);
    printId(ti4, 4);

    printf("--- Test 5 (getData) ---\n");
    textId *pti = NULL;
    int n = 0;
    // Musimy użyć tablicy modyfikowalnej (char[]), a nie literału stringa (char*), bo strtok modyfikuje dane
    char tc[] = "11:Devil lived;2:Race fast, safe car;3:Was it a cat I saw;4:Able was I ere I saw Elba";
    
    if(getData(tc, &pti, &n)) {
        printId(pti, n);
    }

    printf("--- Test 6 (getData + sort) ---\n");
    // Ponowne przygotowanie danych, bo poprzednie tc zostało pocięte przez strtok
    char tc2[] = "11:Devil lived;2:Race fast, safe car;3:Was it a cat I saw;4:Able was I ere I saw Elba";
    free(pti); // Czyścimy pamięć z poprzedniego testu
    pti = NULL;
    n = 0;

    if(getData(tc2, &pti, &n)) {
        sortTextId(pti, n);
        printId(pti, n);
    }

    // Sprzątanie po malloc
    if (pti) free(pti);

    return 0;
}