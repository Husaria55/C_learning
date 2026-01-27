#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Bufor musi być większy niż najdłuższy znak (7) + enter + null.
// Dajemy 16 dla bezpieczeństwa.
#define BUFFER_SIZE 16

const char BANDS[] = "HF,SN,SO,SP,SQ,SR,3Z";

int is_valid_callsign(char msg[]);

int main() {
    char msg[BUFFER_SIZE];

    // Wczytanie
    if (fgets(msg, BUFFER_SIZE, stdin) == NULL) {
        printf("Error");
        return 1;
    }

    // 1. Usuwanie znaku nowej linii (Enter) z końca - KLUCZOWE
    // strcspn szuka pierwszego wystąpienia \n i zwraca jego indeks
    msg[strcspn(msg, "\n")] = '\0';

    if (is_valid_callsign(msg)) {
        printf("1"); // Poprawny
    } else {
        printf("0"); // Niepoprawny
    }

    return 0;
}

int is_valid_callsign(char msg[]) {
    size_t len = strlen(msg);

    // Długość: min 4 (np. SP1A), max 7 (np. SP9ABCD)
    // Prefiks (2) + Cyfra (1) + Sufiks (1-4) = 4 do 7 znaków.
    if (len < 4 || len > 7) {
        return 0;
    }

    // 2. Sprawdzenie prefiksu (dwa pierwsze znaki)
    // Twój sposób z pętlą po stringu bands jest bardzo sprytny i wydajny!
    int prefix_ok = 0;
    size_t bands_len = strlen(BANDS);
    
    // Zamieniamy pierwsze 2 znaki na duże litery dla pewności
    char p1 = toupper(msg[0]);
    char p2 = toupper(msg[1]);

    for (int i = 0; i < bands_len; i += 3) {
        if (p1 == BANDS[i] && p2 == BANDS[i+1]) {
            prefix_ok = 1;
            break;
        }
    }

    if (!prefix_ok) return 0;

    // 3. Trzeci znak musi być cyfrą
    if (!isdigit(msg[2])) return 0;

    // 4. Ostatni znak musi być literą (zgodnie z treścią zadania)
    if (!isalpha(msg[len - 1])) return 0;

    // 5. Sprawdzenie znaków "pomiędzy" cyfrą a ostatnim znakiem
    // Od indeksu 3 do przedostatniego
    for (int i = 3; i < len - 1; i++) {
        // Muszą to być litery lub cyfry
        if (!isalnum(msg[i])) {
            return 0;
        }
    }

    return 1;
}