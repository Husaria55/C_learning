/* Napisz program sprawdzający, czy wpisana liczba całkowita jest liczbą pierwszą. Program wypisuje komunikat "Liczba pierwsza" lub "To nie jest liczba pierwsza", ewentualnie "Error" jeśli był błąd w danych, np. litera zamiast liczby.

Przykład:

We: 13

Wy: Liczba pierwsza*/

#include <stdio.h>
int is_prime(int num);
int main() {
    int num;
    int is_success = scanf("%d", &num);
    if (is_success != 1){
        printf("Error");
        return 1;
    }
    if (is_prime(num)){
        printf("Liczba pierwsza");
    } else{
        printf("To nie jest liczba pierwsza");
    }
    return 0;

}

int is_prime(int num){
    if (num < 2){
        return 0;
    } else if (num == 2){
        return 1;
    } else if (num % 2 == 0){
        return 0;
    }
    for (int i = 3; i*i <= num; i+=2){
        if (num % i == 0){
            return 0;
        }
    }
    return 1;

}