#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>


int main() {
    while (true) {
        int low = 1;
        int high = 100;
        printf("Pomyśl liczbę od 1 do 100.\n");
        printf("Naciśnij Enter, gdy będziesz gotowy...\n");
        getchar(); 

        while (low <= high) {
            int mid = low + (high - low) / 2;
            printf("Czy twoja liczba to %d? (wpisz 'm' jeśli mniejsza, 'w' jeśli większa, 'r' jeśli równa): ", mid);
            char response;
            int u = scanf(" %c", &response);
            if (u == 0) {
                printf("Error\n");
                return 0;
            }
            if (response == 'r') {
                printf("Hurra! Zgadłem twoją liczbę: %d\n", mid);
                break;
            } else if (response == 'm') {
                high = mid - 1;
            } else if (response == 'w') {
                low = mid + 1;
            } else {
                printf("Nieprawidłowa odpowiedź. Proszę użyj 'm', 'w' lub 'r'.\n");
            }
        }
        if (low > high) {
            printf("Wygląda na to, że zaszła pomyłka. Spróbuj ponownie.\n");
        }
        printf("Czy chcesz zagrać ponownie? (t/n): ");
        char play_again;
        int u = scanf(" %c", &play_again);
        if (u == 0 || play_again != 't') {
            printf("Dziękuję za grę!\n");
            break;
    }
}
}