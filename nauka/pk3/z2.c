#include <stdio.h>
#include <string.h>

// Definicja typu węzła
typedef struct tagFamilyNode {
    char parent1[10];
    char parent2[10];
    char child[10];
} familyNode;

// Stała określająca wielkość danych testowych
#define DATA_SIZE 13

// 1. Funkcja wypisująca dzieci danego rodzica
int children(familyNode fn[], char par[]) {
    int found = 0;

    for (int i = 0; i < DATA_SIZE; i++) {
        // Sprawdzamy, czy podana osoba jest rodzicem1 LUB rodzicem2
        if (strcmp(fn[i].parent1, par) == 0 || strcmp(fn[i].parent2, par) == 0) {
            if (found > 0) {
                printf(" "); // Spacja separująca kolejne wyniki
            }
            printf("%s", fn[i].child);
            found = 1;
        }
    }

    if (found == 0) {
        printf("0");
        return 0; // Zwracamy 0 jeśli błąd/brak danych
    }

    return 1; // Zwracamy 1 jeśli się powiodło
}

// 2. Funkcja wypisująca rodzeństwo danej osoby
int siblings(familyNode fn[], char par[]) {
    char p1[10] = "";
    char p2[10] = "";
    int parentsFound = 0;

    // Krok 1: Znajdź rodziców osoby podanej w parametrze 'par'
    for (int i = 0; i < DATA_SIZE; i++) {
        if (strcmp(fn[i].child, par) == 0) {
            strcpy(p1, fn[i].parent1);
            strcpy(p2, fn[i].parent2);
            parentsFound = 1;
            break; // Zakładamy, że dziecko występuje tylko raz jako dziecko
        }
    }

    // Jeśli nie znaleziono rodziców (brak osoby w bazie lub jest to korzeń drzewa bez rodziców)
    if (!parentsFound) {
        printf("0");
        return 0;
    }

    // Krok 2: Szukaj innych dzieci tych samych rodziców
    int foundSibling = 0;
    for (int i = 0; i < DATA_SIZE; i++) {
        // Sprawdzamy czy para rodziców jest ta sama
        if (strcmp(fn[i].parent1, p1) == 0 && strcmp(fn[i].parent2, p2) == 0) {
            // Sprawdzamy czy to nie jest ta sama osoba (nie jesteś swoim rodzeństwem)
            if (strcmp(fn[i].child, par) != 0) {
                if (foundSibling > 0) {
                    printf(" ");
                }
                printf("%s", fn[i].child);
                foundSibling = 1;
            }
        }
    }

    if (foundSibling == 0) {
        printf("0");
        return 0;
    }

    return 1;
}

int main() {
    // Przykładowy graf danych
    familyNode fn1[] = {
        {"T1","C1","G1"},
        {"G1","B12","N1"},
        {"D2","B5","T6"},
        {"D2","B5","T9"},
        {"D8","B6","M1"},
        {"D9","T11","B6"},
        {"T2","R1","W3"},
        {"D9","T11","T2"},
        {"T5","C4","G4"},
        {"T6","R3","W5"},
        {"D7","T21","T5"},
        {"P1","D1","D7"},
        {"P2","D11","D2"}
    };

    printf("--- Test 1: Dzieci P1 ---\n");
    printf("Wynik: ");
    int res1 = children(fn1, "P1");
    printf("\nZwracam: %d\n", res1);

    printf("\n--- Test 2: Rodzenstwo B6 ---\n");
    printf("Wynik: ");
    int res2 = siblings(fn1, "B6");
    printf("\nZwracam: %d\n", res2);
    
    printf("\n--- Test 3: Brak danych (Dzieci X99) ---\n");
    printf("Wynik: ");
    children(fn1, "X99");
    printf("\n");

    return 0;
}