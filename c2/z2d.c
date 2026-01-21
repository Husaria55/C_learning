#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>

int main(){
    int random_numbers[200];
    int max_value = 1000;
    for (int i = 0; i < 200; i++) {
        random_numbers[i] = rand() % (max_value + 1);
    }
    float mean = 0.0;
    for (int i = 0; i < 200; i++) {
        mean += random_numbers[i];
    }
    mean /= 200.0;
    int min_value = random_numbers[0];
    for (int i = 1; i < 200; i++) {
        if (random_numbers[i] < min_value) {
            min_value = random_numbers[i];
        }
    }
    int max_value_found = random_numbers[0];
    for (int i = 1; i < 200; i++) {
        if (random_numbers[i] > max_value_found) {
            max_value_found = random_numbers[i];
        }
    }
    printf("Mean: %.2f\n", mean);
    printf("Min: %d\n", min_value);
    printf("Max: %d\n", max_value_found);
    int longest_rising_seq[200];
    int current_length = 1;
    int max_length = 1;
    longest_rising_seq[0] = random_numbers[0];
    for (int i = 1; i < 200; i++) {
        if (random_numbers[i] > random_numbers[i - 1]) {
            current_length++;
        } else {
            if (current_length > max_length) {
                max_length = current_length;
                for (int j = 0; j < max_length; j++) {
                    longest_rising_seq[j] = random_numbers[i - current_length + j];
                }
            }
            current_length = 1;
        }
    }
    if (current_length > max_length) {
        max_length = current_length;
        for (int j = 0; j < max_length; j++) {
            longest_rising_seq[j] = random_numbers[200 - current_length + j];
        }
    }
    printf("Longest rising sequence (length %d): ", max_length);
    for (int i = 0; i < max_length; i++) {
        printf("%d ", longest_rising_seq[i]);
    }
    printf("\n");
    int longest_falling_seq[200];
    current_length = 1;
    max_length = 1;
    longest_falling_seq[0] = random_numbers[0];
    for (int i = 1; i < 200; i++) {
        if (random_numbers[i] < random_numbers[i - 1]) {
            current_length++;
        } else {
            if (current_length > max_length) {
                max_length = current_length;
                for (int j = 0; j < max_length; j++) {
                    longest_falling_seq[j] = random_numbers[i - current_length + j];
                }
            }
            current_length = 1;
        }
    }
    if (current_length > max_length) {
        max_length = current_length;
        for (int j = 0; j < max_length; j++) {
            longest_falling_seq[j] = random_numbers[200 - current_length + j];
        }
    }
    printf("Longest falling sequence (length %d): ", max_length);
    for (int i = 0; i < max_length; i++) {
        printf("%d ", longest_falling_seq[i]);
    }
    printf("\n");
    return 0;
}