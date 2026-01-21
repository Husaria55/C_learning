#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
int main() {
    int n;
    n = rand() % 100;
    int user_guess;
    while (true) {
        printf("Guess the number (0-99): ");
        int u = scanf("%d", &user_guess);
        if (u == 0) {
            printf("Error\n");
            return 0;
        }
        if (user_guess < 0 || user_guess > 99) {
            printf("Error\n");
            return 0;
        }
        if (user_guess < n) {
            printf("Too low\n");
        } else if (user_guess > n) {
            printf("Too high\n");
        } else {
            printf("Correct!\n");
            break;
        }
    }
    return 0;
}