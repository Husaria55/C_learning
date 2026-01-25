//Napisz program wypisujący najczęściej powtarzającą się parę znaków (digram, bigram) w tekście wczytanym z pliku, np. programu w C. Załóżmy, że interesują nas tylko pary liter. Nie rozróżniamy dużych i małych liter, czyli "AB", "ab", Ab" i "aB", to te same pary. W wyniku wypisujemy pary małymi literami. Jeśli jakieś digramy mają jednakową liczbę powtórzeń, wypisz je wszystkie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define ALPHABET_SIZE 26

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Użycie: $s <nazwa_pliku>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file==NULL){
        perror("Błąd otwarcia pliku");
        return 1;
    }

    int counts[ALPHABET_SIZE][ALPHABET_SIZE] = {0};

    int current_char;
    int prev_index = -1;

    while ((current_char = fgetc(file)) != EOF){
        if (isalpha((unsigned char)current_char)){
            int current_index = tolower(current_char) - 'a';
            if (prev_index != -1) {
                counts[prev_index][current_index]++;
            }

            prev_index = current_index;
        } else {
            prev_index = -1;
        }

    }
    fclose(file);

    int max_count = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++){
        for (int j = 0; j < ALPHABET_SIZE; j++){
            if (counts[i][j] > max_count){
                max_count = counts[i][j];
            }
        }
    }
    if (max_count > 0) {
        printf("Najczęstsze bigramy (liczba wystąpień: %d):\n", max_count);
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            for (int j = 0; j < ALPHABET_SIZE; j++) {
                if (counts[i][j] == max_count) {
                    // Odtwarzamy znaki z indeksów
                    printf("'%c%c'\n", i + 'a', j + 'a');
                }
            }
        }
    } else {
        printf("Nie znaleziono żadnych par liter w pliku.\n");
    }

    return 0;
}
