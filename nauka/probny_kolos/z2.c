/*Napisz funkcję wypisującą (prntf) posortowane rosnąco liczby całkowite podane w parametrze, jako ciąg liczb oddzielonych przecinkami.

Funkcja wypisuje posortowane liczby w formacie dziesiętnym, a w nawiasie ósewmkowo i szsnastkowo, np. 45 (053 0x2b).

Jeśli jest błąd w danych wejściowych, to funkcja wypisuje tylko 0.

Funkcja zwraca (return): 

1 - jęśli nie było błędu, czyli nie było błędu w danych wejściowych i powiodło się sortowanie
0 - jeśli był błąd 
Przykład parametru funkcji:

"0113,0xFA,89,12,077,0x1c"
Funkcja wypisuje:

12 (014 0xc)
28 (034 0x1c)
63 (077 0x3f)
75 (0113 0x4b)
89  (0131 0x59)
250 (0372 0xfa)
Prototyp funkcji:

int printSorted(char *line);
Uwagi:

Liczba szesnastkowa zaczyna się od '0x' lub '0X', np. 0xFF, 0XA5, 0x1c
Liczba ósemkowa zaczyna się od '0', np. 02347
Liczba dziesiętna zaczyna się od cyfr 1-9, np. 199
Do sortowania można użyć funkcji qsort() zadeklarowanej w <stdlib.h> 
 qsort(void * arr, size_t amount, size_t size, compare);
opis qsort w stdlib*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare_ints(const void *a, const void *b){
    int int_a = *((int *)a);
    int int_b = *((int *)b);

    if(int_a>int_b) return 1;
    if(int_a<int_b) return -1;
    return 0;
}

int printSorted(char *line) {
    if (line == NULL || *line == '\0') {
        printf("0\n");
        return 0;
    }

    int capacity = 1;
    for (char *p = line; *p; p++) {
        if (*p == ',') capacity++;
    }

    int *numbers = (int *)malloc(capacity * sizeof(int));
    if (numbers == NULL) {
        return 0;
    }

    int count = 0;
    char *cursor = line;
    char *endptr;


    while (*cursor != '\0') {
        if (*cursor == ',') {
            printf("0\n");
            free(numbers);
            return 0;
        }

        long val = strtol(cursor, &endptr, 0);

        if (cursor == endptr || (*endptr != '\0' && *endptr != ',')) {
            printf("0\n");
            free(numbers);
            return 0;
        }

        numbers[count++] = (int)val;

        if (*endptr == '\0') {
            break; 
        }
        cursor = endptr + 1; 
    }

    qsort(numbers, count, sizeof(int), compare_ints);

    for (int i = 0; i < count; i++) {
        printf("%d (0%o 0x%x)\n", numbers[i], numbers[i], numbers[i]);
    }

    free(numbers);
    return 1;
}