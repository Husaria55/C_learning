/*Napisz program realizujący:

Wypełnij tablicę 200 elementową liczbami losowymi typu int z zakresu 0..1000, w osobnych pętlach oblicz i wypisz:
średnią, minimalną, maksymalną wartości
najdłuższy spójny, rosnący ciąg
najdłuższy spójny, malejący ciąg*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define LEN 200
int max_value(int nums[]);
int min_value(int nums[]);
float mean(int nums[]);
int print_longest_raising_subsequence(int nums[]);

void print_longest_sequence(int nums[], int increasing) {
    int max_len = 1;      // Długość najdłuższego znalezionego ciągu
    int max_end_idx = 0;  // Indeks końcowy najdłuższego ciągu
    
    int curr_len = 1;     // Długość aktualnie badanego ciągu

    for (int i = 1; i < LEN; i++) {
        int condition;
        
        if (increasing) {
            condition = (nums[i] > nums[i - 1]); // Warunek rosnący
        } else {
            condition = (nums[i] < nums[i - 1]); // Warunek malejący
        }

        if (condition) {
            curr_len++;
        } else {
            // Ciąg przerwany - sprawdzamy czy był rekordem
            if (curr_len > max_len) {
                max_len = curr_len;
                max_end_idx = i - 1;
            }
            curr_len = 1; // Resetujemy licznik
        }
    }

    // Sprawdzenie ostatniego ciągu (jeśli kończy się na ostatnim elemencie tablicy)
    if (curr_len > max_len) {
        max_len = curr_len;
        max_end_idx = LEN - 1;
    }

    // Wypisanie wyników
    printf("Dlugosc: %d\nElementy: ", max_len);
    int start_idx = max_end_idx - max_len + 1;
    for (int i = start_idx; i <= max_end_idx; i++) {
        printf("%d ", nums[i]);
    }
}

int main(){
    int nums[LEN];
    int min = 0;
    int max = 1000;
    unsigned int seed = time(0);
    srand(seed);
    for (int i = 0; i < LEN; i++){
        nums[i]=rand() % (max - min + 1) + min;
    }
    int max_v = max_value(nums);
    printf("%d\n", max_v);
    int min_v = min_value(nums);
    printf("%d\n", min_v);
    float mean_v = mean(nums);
    printf("%f",mean_v);
    print_longest_raising_subsequence(nums);
    return 0;
}

int max_value(int nums[]){
    int max_v = nums[0];
    for (int i = 0; i < LEN; i++){
        max_v = (max_v<nums[i]) ? nums[i] : max_v;
    }
    return max_v;
}

int min_value(int nums[]){
    int min_v = nums[0];
    for (int i = 0; i < LEN; i++){
        min_v = (min_v>nums[i]) ? nums[i] : min_v;
    }
    return min_v;
}

float mean(int nums[]){
    long sum = 0;
    for (int i = 0; i < LEN; i++){
        sum += nums[i];
    }
    return (float)sum/LEN;
}

int print_longest_raising_subsequence(int nums[]){
    int start;
    int end;
    int m_length = 0;
    int prev;
    int curr_len = 0;
    for(int i = 0; i < LEN; i++){
        prev = nums[i];
        
        for(int j = i + 1; j < LEN; j++){
            if(prev<nums[j]){
                curr_len++;
                prev = nums[j];
                
                continue;
            } 
            if (curr_len > m_length){
                start = i;
                end = j-1;
                m_length = curr_len;
                
            }
            curr_len = 0;
            break;
        }
    }
    for(int i = start; i <=end; i++){
        printf("%d ", nums[i]);
    }
}